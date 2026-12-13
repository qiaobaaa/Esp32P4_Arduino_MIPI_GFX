#include "Arduino_ESP32DSIPanel.h"
#include <esp_chip_info.h>
#define TAG "Arduino_ESP32DSIPanel"
#define LCD_CMD_SWRESET          0x01 

/* [DEBUG-TEMP 2026-12-13] 插桩：本板 console 走 USB-Serial-JTAG，Serial 不行，printf 可以 */
#define DSI_TRACE(fmt, ...) do { printf("[DSI] " fmt "\n", ##__VA_ARGS__); fflush(stdout); } while (0)

/* [FIX 2026-12-13] DSI PHY PLL 参考时钟源必须按芯片代次选择。
 * - ESP32-P4 rev < 3.0：只支持 RC_FAST / PLL_F25M / PLL_F20M；
 *   旧头文件把 MIPI_DSI_PHY_CLK_SRC_DEFAULT 映射为 PLL_F20M，可用。
 * - ESP32-P4 rev >= 3.0：只支持 XTAL / APLL / CPLL / SPLL / MPLL，
 *   但兼容宏 MIPI_DSI_PHY_CLK_SRC_DEFAULT 仍等于 legacy 的 PLL_F20M，
 *   会命中 mipi_dsi_ll.h 里的 default: abort()，表现为 esp_lcd_new_dsi_bus()
 *   内部 abort、上电即 panic 无限重启（新板 400MHz / chip rev3.02 的真正崩溃点）。
 * 故 rev>=3.0 时显式指定 XTAL。
 */
#if defined(CONFIG_ESP32P4_SELECTS_REV_LESS_V3)
#define GFX_DSI_PHY_CLK_SRC      MIPI_DSI_PHY_CLK_SRC_DEFAULT /* = PLL_F20M，仅 rev<3.0 可用 */
#define GFX_DSI_PHY_CLK_SRC_NAME "PLL_F20M(legacy default,rev<3.0)"
#define GFX_DSI_PHY_CLK_REF_MHZ  20
#else
#define GFX_DSI_PHY_CLK_SRC      MIPI_DSI_PHY_PLLREF_CLK_SRC_XTAL /* rev>=3.0 必须显式选 XTAL */
#define GFX_DSI_PHY_CLK_SRC_NAME "XTAL(rev>=3.0)"
#define GFX_DSI_PHY_CLK_REF_MHZ  40
#endif

#if defined(ESP32) && (CONFIG_IDF_TARGET_ESP32P4)
Arduino_ESP32DSIPanel::Arduino_ESP32DSIPanel(
    uint32_t hsync_pulse_width, uint32_t hsync_back_porch, uint32_t hsync_front_porch,
    uint32_t vsync_pulse_width, uint32_t vsync_back_porch, uint32_t vsync_front_porch,
    uint32_t prefer_speed,uint32_t lane_bit_rate /*新增成员变量*/)
    : _hsync_pulse_width(hsync_pulse_width), _hsync_back_porch(hsync_back_porch), _hsync_front_porch(hsync_front_porch),
      _vsync_pulse_width(vsync_pulse_width), _vsync_back_porch(vsync_back_porch), _vsync_front_porch(vsync_front_porch),
      _prefer_speed(prefer_speed),
	  _lane_bit_rate(lane_bit_rate)/*新增成员变量*/
{
}

bool Arduino_ESP32DSIPanel::begin(int16_t w, int16_t h, int32_t speed, const lcd_init_cmd_t *init_operations, size_t init_operations_len)
{
  /* [DEBUG-TEMP] Arduino 默认 CORE_DEBUG_LEVEL=0，连 ESP_LOGE 都会被过滤，所以这里强制打开全部日志 */
  esp_log_level_set(TAG, ESP_LOG_DEBUG);
  DSI_TRACE("begin enter: w=%d h=%d speed=%ld lane_cfg=%lu", (int)w, (int)h, (long)speed, (unsigned long)_lane_bit_rate);

  /* [ADD 2026-12-13] 把芯片代次与实际生效的 PHY PLL 参考时钟暴露出来 */
  esp_chip_info_t chip_info = {};
  esp_chip_info(&chip_info);
  DSI_TRACE("chip: rev=%d.%02d (raw=%d) | PHY PLL ref = %s @ %d MHz",
            (int)(chip_info.revision / 100), (int)(chip_info.revision % 100), (int)chip_info.revision,
            GFX_DSI_PHY_CLK_SRC_NAME, (int)GFX_DSI_PHY_CLK_REF_MHZ);

  if (speed == GFX_NOT_DEFINED)
  {
    if (_prefer_speed != GFX_NOT_DEFINED)
    {
      speed = _prefer_speed;
    }
    else
    {
      speed = 56000000L;
    }
  }

  /* [ADD 2026-12-13] 入参自检：宁可给一行可读错误，也不要进 IDF 里 abort */
  if (w <= 0 || h <= 0)
  {
    DSI_TRACE("FAIL: invalid panel size %dx%d", (int)w, (int)h);
    return false;
  }
  int32_t dpi_clk_mhz = (int32_t)((speed + 500000L) / 1000000L); /* 四舍五入，避免 20.5MHz 被静默截断成 20 */
  if (dpi_clk_mhz < 1 || dpi_clk_mhz > 300)
  {
    DSI_TRACE("FAIL: dpi_clk %ld MHz out of range (1..300), speed=%ld Hz", (long)dpi_clk_mhz, (long)speed);
    return false;
  }
  DSI_TRACE("speed resolved = %ld Hz (dpi_clk=%ld MHz)", (long)speed, (long)dpi_clk_mhz);

  /* [ADD 2026-12-13] lane 数与 lane bit rate：让构造函数的 _lane_bit_rate 真正生效 + 下限护栏 */
  uint8_t dsi_data_lanes = 1; /* 0 表示由 IDF 自动取最大 lane 数 */
  uint32_t dsi_lane_bit_rate = _lane_bit_rate;
  if (dsi_lane_bit_rate == 0 || dsi_lane_bit_rate == 0xFFFFFFFFu)
  {
    dsi_lane_bit_rate = DEFAULT_MIPI_DSI_LANE_BIT_RATE_MBPS;
  }
  /* RGB565 = 16 bit/px；DSI 有包头/EoT/CRC 开销，留 25% 余量 */
  uint32_t dsi_min_bit_rate = (uint32_t)(((uint64_t)dpi_clk_mhz * 16u * 5u) / (4u * dsi_data_lanes));
  if (dsi_lane_bit_rate < dsi_min_bit_rate)
  {
    DSI_TRACE("WARN: lane_bit_rate %lu Mbps < required %lu Mbps, raised to minimum",
              (unsigned long)dsi_lane_bit_rate, (unsigned long)dsi_min_bit_rate);
    dsi_lane_bit_rate = dsi_min_bit_rate;
  }
  if (dsi_lane_bit_rate > 2000)
  {
    DSI_TRACE("FAIL: lane_bit_rate %lu Mbps out of range (<=2000)", (unsigned long)dsi_lane_bit_rate);
    return false;
  }
  /* [ADD 2026-12-14] 超配告警：链路速率远超需求时，部分面板 HS 锁不上会表现为白屏
     （本库实测：240x320@20MHz 屏在 750 / 1000 Mbps 正常，1400 Mbps 白屏但无 panic） */
  if (dsi_lane_bit_rate > dsi_min_bit_rate * 3u)
  {
    DSI_TRACE("WARN: lane_bit_rate %lu Mbps exceeds 3x required (%lu Mbps); if the panel stays blank, lower it (750/1000 are field-proven)",
              (unsigned long)dsi_lane_bit_rate, (unsigned long)dsi_min_bit_rate);
  }
  DSI_TRACE("effective: lanes=%d lane_bit_rate=%lu Mbps", (int)dsi_data_lanes, (unsigned long)dsi_lane_bit_rate);

  esp_ldo_channel_handle_t ldo_mipi_phy = NULL;
  esp_ldo_channel_config_t ldo_mipi_phy_config = {
      .chan_id = EXAMPLE_MIPI_DSI_PHY_PWR_LDO_CHAN,
      .voltage_mv = EXAMPLE_MIPI_DSI_PHY_PWR_LDO_VOLTAGE_MV,
  };
  DSI_TRACE("step1 esp_ldo_acquire_channel(chan=%d, %d mV)", (int)EXAMPLE_MIPI_DSI_PHY_PWR_LDO_CHAN, (int)EXAMPLE_MIPI_DSI_PHY_PWR_LDO_VOLTAGE_MV);
  esp_err_t err = esp_ldo_acquire_channel(&ldo_mipi_phy_config, &ldo_mipi_phy);
  if (err != ESP_OK)
  {
    DSI_TRACE("FAIL step1 esp_ldo_acquire_channel(chan=%d, %d mV): %s",
              (int)EXAMPLE_MIPI_DSI_PHY_PWR_LDO_CHAN, (int)EXAMPLE_MIPI_DSI_PHY_PWR_LDO_VOLTAGE_MV, esp_err_to_name(err));
    return false;
  }
  ESP_LOGI(TAG, "MIPI DSI PHY Powered on");
  DSI_TRACE("step1 OK: ldo acquired");

  esp_lcd_dsi_bus_config_t bus_config = {
      .bus_id = 0,
      .num_data_lanes = dsi_data_lanes,
      .phy_clk_src = GFX_DSI_PHY_CLK_SRC, /*[FIX] 按芯片代次选 DSI PHY PLL 参考时钟源*/
      .lane_bit_rate_mbps = (float)dsi_lane_bit_rate, /*[FIX] _lane_bit_rate 真正生效（原来是写死的 1000）*/
  };
  esp_lcd_dsi_bus_handle_t mipi_dsi_bus = NULL;

  DSI_TRACE("step2 esp_lcd_new_dsi_bus (lanes=%d, lane_bit_rate=%d Mbps, phy_clk_src=%s)", (int)bus_config.num_data_lanes, (int)bus_config.lane_bit_rate_mbps, GFX_DSI_PHY_CLK_SRC_NAME);
  err = esp_lcd_new_dsi_bus(&bus_config, &mipi_dsi_bus);
  if (err != ESP_OK)
  {
    DSI_TRACE("FAIL step2 esp_lcd_new_dsi_bus: %s (lanes=%d bitrate=%lu phy_clk_src=%s)",
              esp_err_to_name(err), (int)bus_config.num_data_lanes,
              (unsigned long)dsi_lane_bit_rate, GFX_DSI_PHY_CLK_SRC_NAME);
    return false;
  }
  DSI_TRACE("step2 OK: dsi bus created");

  ESP_LOGI(TAG, "Install MIPI DSI LCD control panel");
  esp_lcd_dbi_io_config_t dbi_config = {
      .virtual_channel = 0,
      .lcd_cmd_bits = 8,
      .lcd_param_bits = 8,
  };
  esp_lcd_panel_io_handle_t io_handle = NULL;
  DSI_TRACE("step3 esp_lcd_new_panel_io_dbi (vc=0, cmd8/param8)");
  err = esp_lcd_new_panel_io_dbi(mipi_dsi_bus, &dbi_config, &io_handle);
  if (err != ESP_OK)
  {
    DSI_TRACE("FAIL step3 esp_lcd_new_panel_io_dbi: %s", esp_err_to_name(err));
    return false;
  }
  DSI_TRACE("step3 OK: dbi io created");

  esp_lcd_dpi_panel_config_t dpi_config = {
      .virtual_channel = 0,
      .dpi_clk_src = MIPI_DSI_DPI_CLK_SRC_DEFAULT,
      .dpi_clock_freq_mhz = (uint16_t)dpi_clk_mhz, /*[FIX] 用四舍五入后的 MHz 值 */
      .pixel_format = LCD_COLOR_PIXEL_FORMAT_RGB565,
      .num_fbs = 2,
      .video_timing = {
          .h_size = w,
          .v_size = h,
          .hsync_pulse_width = _hsync_pulse_width,
          .hsync_back_porch = _hsync_back_porch,
          .hsync_front_porch = _hsync_front_porch,
          .vsync_pulse_width = _vsync_pulse_width,
          .vsync_back_porch = _vsync_back_porch,
          .vsync_front_porch = _vsync_front_porch,
      },
      .flags = {
          .use_dma2d = true,
      },
  };

  const esp_lcd_panel_dev_config_t panel_config = {
      .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
      .bits_per_pixel = 16,
  };

  // Create MIPI DPI panel
  DSI_TRACE("step4 esp_lcd_new_panel_dpi (dpi_clk=%d MHz, num_fbs=%d, dma2d=%d, h=%d v=%d)",
            (int)dpi_config.dpi_clock_freq_mhz, (int)dpi_config.num_fbs, (int)dpi_config.flags.use_dma2d, (int)w, (int)h);
  err = esp_lcd_new_panel_dpi(mipi_dsi_bus, &dpi_config, &_panel_handle);
  if (err != ESP_OK)
  {
    DSI_TRACE("FAIL step4 esp_lcd_new_panel_dpi: %s (dpi_clk=%ld MHz, %dx%d)", esp_err_to_name(err), (long)dpi_clk_mhz, (int)w, (int)h);
    return false;
  }
  DSI_TRACE("step4 OK: dpi panel handle=%p", (void *)_panel_handle);
  /*
  if (_panel_handle)
    { // Perform software reset
        ESP_RETURN_ON_ERROR(esp_lcd_panel_io_tx_param(io_handle, LCD_CMD_SWRESET, NULL, 0), TAG, "send command failed");
        vTaskDelay(pdMS_TO_TICKS(20));
    }
  
  
  ESP_RETURN_ON_ERROR(esp_lcd_panel_io_tx_param(io_handle, LCD_CMD_SWRESET, NULL, 0), TAG, "send command failed");
        vTaskDelay(pdMS_TO_TICKS(20));
  
  ESP_RETURN_ON_ERROR(esp_lcd_panel_io_tx_param(io_handle, LCD_CMD_SWRESET, NULL, 0), TAG, "send command failed");
    vTaskDelay(pdMS_TO_TICKS(150));
  esp_err_t sleep_out_ret = esp_lcd_panel_io_tx_param(io_handle, 0x11, NULL, 0);
	if (sleep_out_ret == ESP_OK)
	{
		ESP_LOGI(TAG, "Sent Sleep Out (0x11) command successfully.");
		printf("%d\n",666);
		vTaskDelay(pdMS_TO_TICKS(120)); // 等待屏幕退出休眠
	}
	else
	{
		ESP_LOGE(TAG, "Failed to send Sleep Out (0x11) command: %s", esp_err_to_name(sleep_out_ret));
		printf("%d\n",777);
	}
	 // 准备接收缓冲区
    uint8_t id_data[4] = {0}; // 准备4个字节的缓冲区，以防万一

    // 执行读命令 0x04 (read_display_id)
    // MIPI DSI读操作通常是异步的，ESP-IDF的实现会阻塞等待结果
    esp_err_t ret = esp_lcd_panel_io_rx_param(io_handle, 0xA1, id_data, 3); // 期望读取3个字节

    if (ret == ESP_OK)
    {
        ESP_LOGI(TAG, "Successfully read display ID!");
        ESP_LOGI(TAG, "ID[0]: 0x%02X", id_data[0]);
        ESP_LOGI(TAG, "ID[1]: 0x%02X", id_data[1]);
        ESP_LOGI(TAG, "ID[2]: 0x%02X", id_data[2]);
		printf("%d\n",888);
		printf("%d\n",id_data[0]);
		printf("%d\n",id_data[1]);
		printf("%d\n",id_data[2]);
        // 根据ST7701数据手册，ID通常是 0x77, 0x01, 加上其他版本号
        // 如果读到的不是全0或全FF，那就说明通信链路是通的！
    }
    else
    {
		printf("%d\n",999);
        ESP_LOGE(TAG, "Failed to read display ID. Error: %s", esp_err_to_name(ret));
        ESP_LOGE(TAG, "This likely indicates a hardware connection issue (power, reset, or MIPI DSI lines P/N reversed) or a fundamental configuration error.");
    }

    uint8_t power_mode_data[2] = {0}; // 准备2个字节以防万一

    // 执行读命令 0x0A (get_power_mode)
    ret = esp_lcd_panel_io_rx_param(io_handle, 0x0A, power_mode_data, 1); // 期望读取1个字节

    if (ret == ESP_OK)
    {
        ESP_LOGI(TAG, "Successfully read Power Mode!");
        ESP_LOGI(TAG, "Power Mode: 0x%02X", power_mode_data[0]);
        // 在Sleep Out之后，这个值通常不是0。如果读到非FF的值，比如0x9C, 0x8C等，就说明通信成功了。
		printf("%d\n",123456);
		printf("%d\n",power_mode_data[0]);
       // return ret;
    }
    else
    {
		printf("%d\n",21525575);
        ESP_LOGE(TAG, "Failed to read Power Mode. Error: %s", esp_err_to_name(ret));
        //return ESP_FAIL;
    }
	
	//esp_lcd_panel_reset(_panel_handle);
  //ESP_RETURN_ON_ERROR(esp_lcd_panel_io_tx_param(io_handle, LCD_CMD_SWRESET, NULL, 0), TAG, "send command failed");
  //      vTaskDelay(pdMS_TO_TICKS(20));
		*/
	
  DSI_TRACE("step5 tx %d init cmds", (int)init_operations_len);
  for (size_t i = 0; i < init_operations_len; i++)
  {
    // Send command
    err = esp_lcd_panel_io_tx_param(io_handle, init_operations[i].cmd, init_operations[i].data, init_operations[i].data_bytes);
    if (err != ESP_OK)
    {
      DSI_TRACE("FAIL step5 init cmd[%d] 0x%02X: %s", (int)i, (int)init_operations[i].cmd, esp_err_to_name(err));
      return false;
    }
    vTaskDelay(pdMS_TO_TICKS(init_operations[i].delay_ms));
  }
  DSI_TRACE("step5 OK: init cmds sent");
  ESP_LOGD(TAG, "send init commands success");

  DSI_TRACE("step6 esp_lcd_panel_init");
  err = esp_lcd_panel_init(_panel_handle);
  if (err != ESP_OK)
  {
    DSI_TRACE("FAIL step6 esp_lcd_panel_init: %s", esp_err_to_name(err));
    return false;
  }
  DSI_TRACE("step6 OK: panel_init done -> begin() complete");

  return true;
}

uint16_t *Arduino_ESP32DSIPanel::getFrameBuffer()
{
  if (_panel_handle == NULL)
  {
    DSI_TRACE("FAIL getFrameBuffer: panel not initialized");
    return nullptr;
  }
  void *frame_buffer = nullptr;
  if (esp_lcd_dpi_panel_get_frame_buffer(_panel_handle, 1, &frame_buffer) != ESP_OK)
  {
    DSI_TRACE("FAIL getFrameBuffer: esp_lcd_dpi_panel_get_frame_buffer");
    return nullptr;
  }
  DSI_TRACE("getFrameBuffer -> %p", frame_buffer);

  return ((uint16_t *)frame_buffer);
}

#endif // #if defined(ESP32) && (CONFIG_IDF_TARGET_ESP32P4)
