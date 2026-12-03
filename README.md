# MSPM0G3507 巡线小车

工程包含八路灰度巡线、编码器测速、双轮 PID、MPU6050 驱动和串口调试。当前 `ALL_TEST/empty.c` 中 MPU6050 初始化及陀螺仪转向段保持注释状态。

## 工程入口与验证

- 主程序：`ALL_TEST/empty.c`；应用代码：`ALL_TEST/UserCode/`。
- Keil 工程：`ALL_TEST/keil/empty_LP_MSPM0G3507_nortos_keil.uvprojx`，记录的目标为 MSPM0G3507、ARM Compiler 6.18；需本机安装相应 TI SDK。
- SysConfig 配置：`ALL_TEST/empty.syscfg`；生成配置：`ALL_TEST/ti_msp_dl_config.c` 与 `.h`。
- 电脑端回归：在根目录运行 `python -m unittest discover -s tests -v`，需要 Python 3 和 C99 编译器（默认 `cc`，可通过 `CC` 指定）。该测试编译实际串口字符串函数，并模拟字节发送。

本轮维护记录与板测步骤见 [维护记录](docs/MAINTENANCE_2026-12-03.md)。原控制参数、引脚、主循环及已注释功能保持现状；本环境未进行完整 Keil 编译或硬件实测。

## 原项目备注与 TI 模板说明

由于拍摄时没有对应场地，所以我将带有mpu6050在main里的有关代码注释掉了，正常来说在8路灰度寻到线的时候，会有20度左右的偏移角度

## Example Summary

Empty project using DriverLib.
This example shows a basic empty project using DriverLib with just main file
and SysConfig initialization.

## Peripherals & Pin Assignments

| Peripheral | Pin | Function |
| --- | --- | --- |
| SYSCTL |  |  |
| DEBUGSS | PA20 | Debug Clock |
| DEBUGSS | PA19 | Debug Data In Out |

## BoosterPacks, Board Resources & Jumper Settings

Visit [LP_MSPM0G3507](https://www.ti.com/tool/LP-MSPM0G3507) for LaunchPad information, including user guide and hardware files.

| Pin | Peripheral | Function | LaunchPad Pin | LaunchPad Settings |
| --- | --- | --- | --- | --- |
| PA20 | DEBUGSS | SWCLK | N/A | <ul><li>PA20 is used by SWD during debugging<br><ul><li>`J101 15:16 ON` Connect to XDS-110 SWCLK while debugging<br><li>`J101 15:16 OFF` Disconnect from XDS-110 SWCLK if using pin in application</ul></ul> |
| PA19 | DEBUGSS | SWDIO | N/A | <ul><li>PA19 is used by SWD during debugging<br><ul><li>`J101 13:14 ON` Connect to XDS-110 SWDIO while debugging<br><li>`J101 13:14 OFF` Disconnect from XDS-110 SWDIO if using pin in application</ul></ul> |

### Device Migration Recommendations
This project was developed for a superset device included in the LP_MSPM0G3507 LaunchPad. Please
visit the [CCS User's Guide](https://software-dl.ti.com/msp430/esd/MSPM0-SDK/latest/docs/english/tools/ccs_ide_guide/doc_guide/doc_guide-srcs/ccs_ide_guide.html#sysconfig-project-migration)
for information about migrating to other MSPM0 devices.

### Low-Power Recommendations
TI recommends to terminate unused pins by setting the corresponding functions to
GPIO and configure the pins to output low or input with internal
pullup/pulldown resistor.

SysConfig allows developers to easily configure unused pins by selecting **Board**→**Configure Unused Pins**.

For more information about jumper configuration to achieve low-power using the
MSPM0 LaunchPad, please visit the [LP-MSPM0G3507 User's Guide](https://www.ti.com/lit/slau873).

## Example Usage

Compile, load and run the example.
