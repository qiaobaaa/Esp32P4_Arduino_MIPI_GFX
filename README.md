# Esp32P4_Arduino_MIPI_GFX

MIPI-DSI 屏幕驱动库（ESP32-P4 / Arduino 环境），基于 [Arduino_GFX](https://github.com/moononournation/Arduino_GFX) 扩展，可直接配合 LVGL 9 使用。
A MIPI-DSI display driver for ESP32-P4 in the Arduino environment, extending [Arduino_GFX](https://github.com/moononournation/Arduino_GFX). Works with LVGL 9.

[English](#english) | [中文](#中文)

---

## English

### Why this library

Arduino_GFX covers SPI/QSPI/RGB panels but has no MIPI-DSI backend for ESP32-P4. This library adds:

- `Arduino_ESP32DSIPanel` — DSI bus + LDO + DPI panel bring-up
- `Arduino_DSI_Display` — Arduino_GFX-compatible display with a DMA-able double frame buffer (`num_fbs = 2`)
- Per-panel presets in `src/config/displays_config.h`, selected via `CURRENT_SCREEN`

### Chip revision compatibility (read this first)

ESP32-P4 has two silicon generations with **incompatible** clock trees. In the Arduino IDE the choice is `Tools → Chip Variant`:

| Chip Variant | Chip revision | CPU | DSI PHY PLL reference | Status |
|---|---|---|---|---|
| `Before v3.00` (`prev3`) | v1.x | 360 MHz | `PLL_F20M` @ 20 MHz | supported |
| `v3.00 or newer` (`postv3`) | v3.x (tested **3.02**) | 400 MHz | `XTAL` @ 40 MHz | supported |

**The v3.x trap.** `soc/clk_tree_defs.h` still maps the backward-compatible macro `MIPI_DSI_PHY_CLK_SRC_DEFAULT` to the **legacy** `SOC_MOD_CLK_PLL_F20M`, which the same header documents as *"only available on esp32p4 version < 3.0"*. On rev >= 3.0 that value falls into `default: abort()` in `hal/mipi_dsi_ll.h` (~line 218), so the chip panics **inside `esp_lcd_new_dsi_bus()`** at power-on and never reaches `setup()`. No `ESP_LOGE`, nothing readable on the console.

This library picks the clock source at compile time:

```c
#if defined(CONFIG_ESP32P4_SELECTS_REV_LESS_V3)
#define GFX_DSI_PHY_CLK_SRC  MIPI_DSI_PHY_CLK_SRC_DEFAULT       /* PLL_F20M, rev < 3.0 */
#else
#define GFX_DSI_PHY_CLK_SRC  MIPI_DSI_PHY_PLLREF_CLK_SRC_XTAL   /* XTAL,     rev >= 3.0 */
#endif
```

Build with `ChipVariant=postv3` on a v3.x board and `ChipVariant=prev3` on an older one. Nothing to edit by hand.

### Requirements

- `esp32` Arduino core **3.3.x** (tested with 3.3.10-cn / IDF v5.5.4)
- [Arduino_GFX](https://github.com/moononournation/Arduino_GFX)
- LVGL 9.x only for `examples/LVGLV9_Arduino`
- 16 MB flash + partition scheme `app3M_fat9M_16MB` recommended when using large fonts

### Quick start

```cpp
#include <Arduino_GFX_Library.h>

#define CURRENT_SCREEN SCREEN_2_8_DSI_TOUCH_A   // see src/config/displays_config.h

Arduino_ESP32DSIPanel *panel = new Arduino_ESP32DSIPanel(
    display_cfg.hsync_pulse_width, display_cfg.hsync_back_porch, display_cfg.hsync_front_porch,
    display_cfg.vsync_pulse_width, display_cfg.vsync_back_porch, display_cfg.vsync_front_porch,
    display_cfg.prefer_speed,      // DPI pixel clock in Hz
    display_cfg.lane_bit_rate);    // Mbps - pass it, otherwise 750 is used

Arduino_DSI_Display *gfx = new Arduino_DSI_Display(
    display_cfg.width, display_cfg.height, panel,
    display_cfg.rotation, display_cfg.auto_flush, display_cfg.rst_pin,
    display_cfg.init_cmds, display_cfg.init_cmds_size);

void setup() {
  if (!gfx->begin()) {                 // returns false instead of aborting
    printf("DSI init failed, check the [DSI] FAIL lines above\n");
    while (1) delay(1000);
  }
  gfx->fillScreen(RGB565_BLACK);
}
```

### API

**`Arduino_ESP32DSIPanel(hsync_pw, hsync_bp, hsync_fp, vsync_pw, vsync_bp, vsync_fp, prefer_speed, lane_bit_rate)`**

`lane_bit_rate` (Mbps) is **now honoured** (it used to be hard-coded to 1000):

| Input | Behaviour |
|---|---|
| `0` or `0xFFFFFFFF` | falls back to `DEFAULT_MIPI_DSI_LANE_BIT_RATE_MBPS` (750) |
| below theoretical minimum | raised to the minimum, a `WARN` line is printed |
| above 2000 | rejected, `begin()` returns `false` |

Theoretical minimum = `dpi_clk_MHz * 16 (RGB565) / lanes`, plus a 25 % packet-overhead margin. Example: 240x320 @ 20 MHz, 1 lane -> 400 Mbps required.

Measured on that exact panel (240x320, rev 3.02 / 400 MHz, 1 lane, same init sequence):

| `lane_bit_rate` | PHY band / `hs_freq_range_sel` | Result |
|---|---|---|
| 750 (library default) | 24 / 25 | OK |
| 1000 (preset in `displays_config.h`) | 29 / 42 | OK |
| 1400 | 37 / 44 | **blank screen, no panic** |

1400 is a *legal* band in the chip's PLL table (39 bands, 80-1500 Mbps), so it is not rejected by the driver: LP commands still go through (`step1..step6 OK`) while nothing reaches the screen. **A legal bit rate is not necessarily a usable one** - keep it close to what the panel actually needs. A `WARN` is printed when the rate exceeds 3x the theoretical minimum.

**`begin(w, h, speed, init_ops, len)`** — validates inputs (size, `dpi_clk` within 1..300 MHz, lane count, bit rate) and returns `false` with a `[DSI] FAIL stepN ...: <esp_err_name>` line instead of calling `abort()`. `dpi_clk` is rounded, so values like 20.5 MHz are no longer silently truncated.

**`getFrameBuffer()`** — returns `nullptr` on error instead of aborting.

### Debug output

Traces use `printf` + `fflush(stdout)`, **not** `Serial.printf`. On boards whose console is the USB-Serial-JTAG peripheral, `Serial` output may be invisible while `printf` still reaches the host. To silence the traces, turn the `DSI_TRACE(...)` macro in `src/databus/Arduino_ESP32DSIPanel.cpp` into a no-op.

### Troubleshooting

| Symptom | Likely cause |
|---|---|
| Panic at power-on, `abort() was called`, `MEPC` inside `mipi_dsi_ll.h` | DSI PHY clock source does not match the silicon generation — use this library's fixed version |
| Panel works but no serial output | console is USB-Serial-JTAG; use `printf` or the IDF monitor |
| White / garbled screen | `CURRENT_SCREEN` does not match the physical panel, or `init_cmds` / timings are wrong |
| `Sketch too big` | switch to a 16 MB partition scheme such as `app3M_fat9M_16MB` |

### Changelog

- **0.2.0 (2026-12)** — Default `lane_bit_rate` preset of the 240x320 DSI panel lowered from 1400 to 1000 Mbps after field measurement (750 / 1000 render, 1400 renders nothing). Added a `WARN` when the requested rate exceeds 3x the theoretical minimum. Bilingual README, refreshed `library.properties` metadata.
- **0.1.x (2026-12)** — ESP32-P4 rev >= 3.0 support: the DSI PHY PLL clock source is selected by chip generation (fixes the power-on panic on v3.x; verified on rev 3.02 / 400 MHz). The constructor's `lane_bit_rate` is now really used, with range guards. `ESP_ERROR_CHECK` replaced by error returns plus readable `[DSI] FAIL` traces. `dpi_clk` rounding. Null-safety in `getFrameBuffer()`.

### License

See [LICENSE](LICENSE).

---

## 中文

### 这个库解决什么

Arduino_GFX 有 SPI / QSPI / RGB 屏的驱动，但没有 ESP32-P4 的 MIPI-DSI 后端。本库补上这一层：

- `Arduino_ESP32DSIPanel`：DSI 总线、LDO 供电、DPI 面板初始化
- `Arduino_DSI_Display`：兼容 Arduino_GFX 的显示对象，双帧缓冲（`num_fbs = 2`），支持 DMA
- 面板参数预设放在 `src/config/displays_config.h`，用 `CURRENT_SCREEN` 选择

### 芯片版本兼容（重点）

ESP32-P4 有两代芯片，时钟树**互不兼容**。Arduino IDE 里对应 `工具 → Chip Variant`：

| Chip Variant | 芯片版本 | CPU | DSI PHY PLL 参考时钟 | 状态 |
|---|---|---|---|---|
| `Before v3.00`（prev3） | v1.x | 360 MHz | `PLL_F20M` @ 20 MHz | 支持 |
| `v3.00 or newer`（postv3） | v3.x（已实测 **3.02**） | 400 MHz | `XTAL` @ 40 MHz | 支持 |

**v3.x 的坑**：IDF 的 `soc/clk_tree_defs.h` 为向后兼容，把 `MIPI_DSI_PHY_CLK_SRC_DEFAULT` 仍然映射到 legacy 的 `SOC_MOD_CLK_PLL_F20M`，而同文件明确标注该值 *"only available on esp32p4 version < 3.0"*。在 rev >= 3.0 上它会落进 `hal/mipi_dsi_ll.h` 的 `default: abort()`（约 218 行），于是芯片在 **`esp_lcd_new_dsi_bus()` 内部 panic**，上电后根本进不到 `setup()`，串口上连一行 `ESP_LOGE` 都看不到。

本库在编译期选好时钟源：

```c
#if defined(CONFIG_ESP32P4_SELECTS_REV_LESS_V3)
#define GFX_DSI_PHY_CLK_SRC  MIPI_DSI_PHY_CLK_SRC_DEFAULT       /* PLL_F20M，rev < 3.0 */
#else
#define GFX_DSI_PHY_CLK_SRC  MIPI_DSI_PHY_PLLREF_CLK_SRC_XTAL   /* XTAL，     rev >= 3.0 */
#endif
```

所以新板（v3.x）选 `ChipVariant=postv3`，老板子选 `ChipVariant=prev3`，**不需要改任何代码**。

### 环境要求

- `esp32` Arduino 核心 **3.3.x**（实测 3.3.10-cn / IDF v5.5.4）
- [Arduino_GFX](https://github.com/moononournation/Arduino_GFX)
- LVGL 9.x（仅 `examples/LVGLV9_Arduino` 需要）
- 使用大字体时建议 16 MB Flash + 分区方案 `app3M_fat9M_16MB`

### 快速开始

```cpp
#include <Arduino_GFX_Library.h>

#define CURRENT_SCREEN SCREEN_2_8_DSI_TOUCH_A   // 可选值见 src/config/displays_config.h

Arduino_ESP32DSIPanel *panel = new Arduino_ESP32DSIPanel(
    display_cfg.hsync_pulse_width, display_cfg.hsync_back_porch, display_cfg.hsync_front_porch,
    display_cfg.vsync_pulse_width, display_cfg.vsync_back_porch, display_cfg.vsync_front_porch,
    display_cfg.prefer_speed,      // DPI 像素时钟，单位 Hz
    display_cfg.lane_bit_rate);    // 单位 Mbps，建议显式传入，否则用默认 750

Arduino_DSI_Display *gfx = new Arduino_DSI_Display(
    display_cfg.width, display_cfg.height, panel,
    display_cfg.rotation, display_cfg.auto_flush, display_cfg.rst_pin,
    display_cfg.init_cmds, display_cfg.init_cmds_size);

void setup() {
  if (!gfx->begin()) {                 // 失败返回 false，不再 abort
    printf("DSI 初始化失败，请查看上面的 [DSI] FAIL 行\n");
    while (1) delay(1000);
  }
  gfx->fillScreen(RGB565_BLACK);
}
```

### API 说明

**`Arduino_ESP32DSIPanel(hsync_pw, hsync_bp, hsync_fp, vsync_pw, vsync_bp, vsync_fp, prefer_speed, lane_bit_rate)`**

`lane_bit_rate`（Mbps）**现在真正生效**（之前被写死成 1000）：

| 输入 | 行为 |
|---|---|
| `0` 或 `0xFFFFFFFF` | 退回默认 `DEFAULT_MIPI_DSI_LANE_BIT_RATE_MBPS`（750） |
| 低于理论下限 | 自动抬到下限，并打印 `WARN` |
| 高于 2000 | 拒绝，`begin()` 返回 `false` |

理论下限 = `dpi_clk(MHz) * 16（RGB565 位深） / lanes`，再留 25% 的 DSI 包头开销余量。例如 240x320 @ 20 MHz、1 lane → 需求 400 Mbps。

在同样这块屏上的实测（240x320、rev 3.02 / 400 MHz、1 lane、同一套 init 命令）：

| `lane_bit_rate` | PHY 档位 / `hs_freq_range_sel` | 结果 |
|---|---|---|
| 750（库默认） | 24 / 25 | 正常 |
| 1000（`displays_config.h` 中的预设） | 29 / 42 | 正常 |
| 1400 | 37 / 44 | **白屏，无 panic** |

1400 在芯片 PLL 档位表里是**合法**的（表共 39 档，覆盖 80–1500 Mbps），所以驱动不会拒绝它：LP 命令照样下发成功（`step1..step6 OK`），但画面出不来。**“合法”不等于“可用”**——速率要贴着面板的实际需求走。当速率超过理论下限 3 倍时，库会打印一条 `WARN`。

**`begin(w, h, speed, init_ops, len)`**：先做入参自检（尺寸、`dpi_clk` 1..300 MHz、lane 数、bit rate），失败时返回 `false` 并打印 `[DSI] FAIL stepN ...: <错误名>`，不再 `abort()`。`dpi_clk` 改为四舍五入，20.5 MHz 这类值不会再被静默截断成 20。

**`getFrameBuffer()`**：失败返回 `nullptr`，不再 `abort()`。

### 调试输出

日志走 `printf` + `fflush(stdout)`，**不是** `Serial.printf`。如果板子的 console 是 USB-Serial-JTAG 外设，`Serial` 的输出可能看不到，而 `printf` 能到主机。要关掉日志，把 `src/databus/Arduino_ESP32DSIPanel.cpp` 里的 `DSI_TRACE(...)` 宏改成空实现即可。

### 常见问题

| 现象 | 可能原因 |
|---|---|
| 上电即 panic、`abort() was called`、`MEPC` 落在 `mipi_dsi_ll.h` | 芯片代次与 DSI PHY 时钟源不匹配（见上文），请使用本库的修复版本 |
| 屏幕正常但串口一个字符都没有 | console 是 USB-Serial-JTAG，改用 `printf` 或 IDF 的 monitor |
| 白屏 / 花屏 | `CURRENT_SCREEN` 与实际面板不符，或 `init_cmds`、时序参数不对 |
| 编译提示 `Sketch too big` | 换 16 MB 分区方案，如 `app3M_fat9M_16MB` |

### 更新记录

- **0.2.0（2026-12）** — 240x320 DSI 面板的 `lane_bit_rate` 预设由 1400 下调为 1000 Mbps（同一块屏实测：750 / 1000 出画面，1400 白屏）；新增“请求速率超过理论下限 3 倍”的 `WARN`；README 双语化，`library.properties` 元数据更新。
- **0.1.x（2026-12）** — 支持 ESP32-P4 rev >= 3.0：DSI PHY PLL 参考时钟源按芯片代次选择，修复 v3.x 上电 panic（rev 3.02 / 400 MHz 实测通过）；构造函数传入的 `lane_bit_rate` 真正生效并加范围护栏；`ESP_ERROR_CHECK` 改为错误返回 + 可读 `[DSI] FAIL` 日志；`dpi_clk` 四舍五入；`getFrameBuffer()` 空指针安全。

### 许可证

见 [LICENSE](LICENSE)。
