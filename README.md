# 蓝桥杯嵌入式模拟赛 · STM32G431RBT6 工程集

基于 **STM32G431RBT6**（蓝桥杯嵌入式竞赛实训平台 CT117E-M4）的两套模拟赛工程，均采用「BSP 驱动层 / APP 业务层 / Core 外设层」三层结构，裸机主循环调度，不使用 RTOS。

| 工程 | 题目 | 核心内容 |
|---|---|---|
| [Lanqiao_Moni_1](./Lanqiao_Moni_1) | 水温监测与控温终端 | ADC 采水温、按键设定目标温度 / 手动占空比、双路 PWM 驱动加热与循环泵、LCD 双界面、极值记录 |
| [Lanqiao_Moni_2_1](./Lanqiao_Moni_2_1) | 转速保护与联锁终端 | TIM 输入捕获测速、RUN/LOW/OVR 三态判定、分级报警与 5 秒确认锁定、带回差复位、联锁 PWM 输出、组态编辑界面 |

每个工程目录下的 `README.md` 都有完整的实现说明、引脚分配表、时钟与定时器配置、状态机与逐条题面核对表。

## 目录结构

```
.
├── Lanqiao_Moni_1/
│   ├── APP/            业务层（Main_Task）
│   ├── BSP/            驱动层（lcd / key / led / pwm / MyADC / Show / fonts）
│   ├── Core/           CubeMX 生成的外设初始化与中断
│   ├── MDK-ARM/        Keil 工程（.uvprojx）
│   ├── Lanqiao_Moni_1.ioc
│   └── README.md
├── Lanqiao_Moni_2_1/
│   └── ...（同上，APP 层拆分为 alarm / interlock / measure / param / ui 等模块）
└── .gitignore
```

## 编译与运行

本仓库**未包含** `Drivers/`（STM32 HAL 库 + CMSIS），因为它是官方库、体积大且可由 CubeMX 自动重建。首次编译请按以下步骤：

1. 用 **STM32CubeMX** 打开工程目录下的 `.ioc` 文件；
2. 在 `Project Manager` 中确认工具链为 `MDK-ARM`（Keil V5），然后点击 **GENERATE CODE**，CubeMX 会重新生成 `Drivers/` 目录；
3. 用 **Keil MDK** 打开 `MDK-ARM/<工程名>.uvprojx`，直接 **Build**；
4. 通过 ST-Link / DAP-Link 下载到 CT117E-M4 板即可运行。

> `.gitignore` 已排除 `Drivers/`、Keil 构建输出（`MDK-ARM/<工程名>/`）与本地用户文件，不会把编译产物误提交。

## 环境

- MCU：STM32G431RBT6（Cortex-M4F，80 MHz）
- 工具链：STM32CubeMX + Keil MDK-ARM V5（AC6）
- 开发板：蓝桥杯 CT117E-M4（LCD1602 并口屏、4 键、8 路 LED 经 74HC573 锁存）

## 说明

- 两套工程共用同一块竞赛板与外设驱动思路，`lcd.c` / `key.c` / `led.c` / `pwm.c` 有较高复用度，可对照阅读。
- 引脚 `PC0~PC15` 同时作为 LCD 数据总线与 LED 数据线，靠 74HC573 的 LE 锁存分时复用，这是本系列工程的关键约束。
