# SBC (FS26) 模块 —— LX_Play_S32K358 core0

本目录实现 `SBC_Reqs_List.xlsx`（SBC Monitor Reqs，SSR-SbcMon-001 … -020）中要求的 SBC 监控功能，
目标器件为 FRDM-A-S32K358 板载的 NXP FS26 安全电源管理芯片（SBC）。

> 说明：底层寄存器映射、SPI 帧格式、CRC8（多项式 0x1D，初值 0xFF）以及看门狗挑战应答算法
> 与 NXP RTD `Sbc_fs26` 驱动（`S32K3_RTD_7_0_0`）保持一致；本模块在其之上按本项目风格重新
> 实现，并补齐了需求文档中的监控策略、启动自检和事件上报接口。

---

## 1. 文件结构

| 文件 | 说明 |
| --- | --- |
| `sbc_cfg.h` | 全部硬件绑定、周期、阈值和功能开关（唯一需要按硬件调整的文件） |
| `sbc_spi.h/.c` | LPSPI0 主机、32 位帧阻塞传输、引脚复用和时钟门控 |
| `sbc_fs26_regs.h` | FS26 寄存器地址与位域（本模块用到的子集） |
| `sbc_fs26.h/.c` | FS26 器件驱动：4 字节 SPI 帧 + CRC8、寄存器读写、INIT_FS 配置、看门狗刷新、ABIST、路径自检 |
| `sbc_fccu.h/.c` | S32K3 FCCU 双稳态（bi-stable）协议、极性、EOUT 输出配置（SSR-SbcMon-005/006/007/017） |
| `sbc.h/.c` | SBC 监控模块：上电自检、周期监控、事件上报和系统关断（SSR-SbcMon-001 … -020） |
| `sbc_cli.h/.c` | `sbc` 调试命令：状态、诊断解码、寄存器 dump/读/写、看门狗预览等 |

集成点（已修改）：

| 文件 | 修改 |
| --- | --- |
| `include/Global_Cfg.h` | 增加 `#include "sbc.h"` |
| `Drivers_LX/Sysctrl/sysctrl.c` | `Sysctrl_Init()` 末尾先 `CLI_Init()` 再调用 `SBC_Init()` |
| `Drivers_LX/OS/ostask.c` | 10 ms 任务中调用 `SBC_MainFunction()` |
| `Drivers_LX/CLI/cli.c` | 注册 `sbc` 命令；`CLI_TX_BUF_MAX` 由 256 扩到 1024 以容纳多行诊断输出 |
| `.cproject` | 增加 `Drivers_LX/Sbc` 头文件路径和源目录 |

---

## 2. 需求追溯表

“默认”列说明该功能是否默认生效；标 **配置** 的项默认关闭，原因和开启方法见第 4 节。

| Req ID | 要求摘要 | 实现位置 | 默认 |
| --- | --- | --- | --- |
| SSR-SbcMon-001 | 启动时通过 SPI 读复位原因；RSTB 复位则 1000 ms 内上报 CAN | `SBC_Init` → `SBC_CheckResetReason`（读 `FS_SAFE_IOS_1.RSTB_EVENT`），事件回调 `SBC_ReportEvent` | 生效 |
| SSR-SbcMon-002 | 运行时每 500 ms 读 FS0B；断言则读原因并 1000 ms 内上报 CAN | `SBC_MonitorFs0b`（`FS0B_SNS`），周期 `SBC_CFG_FS0B_PERIOD_MS` | 生效 |
| SSR-SbcMon-003 | 每次看门狗刷新后读安全诊断，有错则 1000 ms 内上报诊断故障 | `SBC_ServiceWatchdog` 读 `FS_DIAG_SAFETY1/2`、`FS_GRL_FLAGS` | 生效 |
| SSR-SbcMon-004 | 初始化阶段通过 SPI 使能外部看门狗 | `SbcFs26_ConfigureInitFs`（`FS_I_WD_CFG`、`FS_WDW_DURATION`、`FS_WD_TOKEN`） | 生效 |
| SSR-SbcMon-005 | FCCU 配置为双稳态（bi-stable）协议 | `SBC_Fccu_Init`（`FCCU_CFG.FOM = 010`） | **配置** |
| SSR-SbcMon-006 | FCCU 极性配置正确 | `SBC_Fccu_Init`（`FCCU_CFG.PS = 0`，正常态 EOUT0=0/EOUT1=1）＋ FS26 `FCCU12_FLT_POL = 1` | **配置** |
| SSR-SbcMon-007 | 每次 RSTB 释放后的 INIT_FS 阶段配置 FCCU | `SBC_Init` 中 `SBC_Fccu_Init()`；`SbcFs26_EnterNormal()` 之后再次 `SBC_Fccu_CheckConfig()/Init()` | **配置** |
| SSR-SbcMon-008 | 启动时 RSTB 路径自检，失败触发功能复位 | `SBC_CheckRstbPath`（`FS_SAFE_IOS_1.RSTB_REQ/RSTB_DIAG`），失败 `SBC_PerformReset()` | **配置** |
| SSR-SbcMon-009 | 启动时复位/故障次数超过 6 次则系统关断 | `SBC_CheckResetCounter`（`FS_I_FSSM.FLT_ERR_CNT` > 6 → `SBC_Shutdown`）；同时 `FLT_ERR_CNT_LIMIT = 6` 由 SBC 硬件兜底 | 生效 |
| SSR-SbcMon-010 | 启动时 FS0B 路径自检，失败触发功能复位 | `SBC_CheckFs0bPath`（`FS0B_REQ/FS0B_DIAG`），成功后重新释放 FS0B | **配置** |
| SSR-SbcMon-011 | 每次 RSTB 释放后的初始化阶段配置故障错误计数器 | `SbcFs26_ConfigureInitFs`（`FS_I_FSSM.FLT_ERR_CNT_LIMIT/FLT_ERR_REACTION`） | 生效 |
| SSR-SbcMon-012 | 启动时检查 SBC 不处于 debug 模式，否则系统关断 | `SBC_CheckDebugMode`（`FS_STATES.FS_DBG_MODE`），必要时先写 `EXIT_DBG_MODE` | 生效 |
| SSR-SbcMon-013 | 初始化阶段通过 SPI 使能外部看门狗监控 | 与 -004 同一实现（`SbcFs26_EnterNormal` 首次良好刷新关闭 INIT_FS） | 生效 |
| SSR-SbcMon-014 | 运行时监控供电轨，严重偏差 100 ms 内关断 | `SBC_MonitorPowerRails`（`FS_OVUV_REG_STATUS`，10 ms 周期）；FS26 侧 `FS_I_OVUV_SAFE_REACTION1/2 = RSTB+FS0B` 硬件兜底 | 生效 |
| SSR-SbcMon-015 | 运行时严格按逻辑/时序响应看门狗挑战 | `SbcFs26_WatchdogRefresh`（挑战应答算法 + 40 ms 刷新，64 ms 窗口，窗口开区间 20…64 ms） | 生效 |
| SSR-SbcMon-016 | 运行时读看门狗故障计数器，达到阈值 100 ms 内关断 | `SBC_ServiceWatchdog`（每次刷新读 `FLT_ERR_CNT`，阈值 `SBC_CFG_WD_FAULT_CNT_THRESHOLD = 3`） | 生效 |
| SSR-SbcMon-017 | 内部致命故障经 FCCU1/FCCU2 输出到 SBC，SBC 100 ms 内关断 | `SBC_Fccu_Init`（`NCF_E`、`EOUT_SIG_EN`、EOUT 双稳态）＋ FS26 `FCCU_CFG = PAIR`、`FCCU12_FS_REACTION = RSTB+FS0B` | **配置** |
| SSR-SbcMon-018 | 启动读 ABIST 状态，失败则系统关断 | `SBC_CheckAbist`（LBIST/ABIST1 状态）；`SbcFs26_RunAbist` 的 ABIST on demand 可通过 `SBC_CFG_ABIST_ON_DEMAND` 打开 | 状态检查生效 / ABIST2 **配置** |
| SSR-SbcMon-019 | 每个看门狗刷新间隔读 SPI CRC 错误，连续 `SbcMon_CrcCnt` 次则 1000 ms 内上报 CAN 警告 | `SBC_ServiceWatchdog`（`FS_DIAG_SAFETY1.SPI_FS_CRC`，连续 3 次） | 生效 |
| SSR-SbcMon-020 | 每 100 ms 读 SBC 温度，连续 7 次超阈值则 1000 ms 内关断 | `SBC_MonitorTemperature`（`M_TSD_FLG` 各稳压器过温标志，连续 7 次 → `SBC_Shutdown`） | 生效 |

### 关于“CAN 上报”

需求中的 CAN 报文由 `SBC_ReportEvent()` 承担。当前工程还没有 CAN 驱动，默认实现把事件打印到 CLI
控制台（`[SBC] event: ...`）。CAN 就绪后，在应用层覆盖该弱函数即可，例如：

```c
void SBC_ReportEvent(SBC_EventType event, uint16 detail)
{
    /* 按事件 ID 组装 SSR-SbcMon 对应的 CAN 报文并发送 */
    CanIf_Transmit(SBC_EVENT_TX_PDU, &frame);
}
```

---

## 3. 关键设计说明

- **SPI 传输**：FS26 每条命令固定 32 个 SCLK；LPSPI 配置成 32 位单帧（`TCR.FRAMESZ = 31`），
  PCS 在整个帧内保持有效，避免多字节连续传输的 FIFO/CS 处理。SCK 约 1 MHz（`SBC_CFG_LPSPI_BAUDRATE`）。
- **寄存器访问**：fail-safe 寄存器帧首字节最高位为 1；INIT_FS 寄存器（`FS_I_*`、`FS_WDW_DURATION`）
  写入时同时写“取反影子寄存器”（地址 +1），与 FS26 安全手册要求一致。
- **看门狗时序**：窗口 64 ms、占空比 31C/68O（开窗约 20…64 ms），每 40 ms 刷新一次，满足 100 ms FTTI，
  且在窗口内留有 ±20 ms 余量。刷新失败/SPI 失败会连续计数并上报。
- **系统关断**：`SBC_Shutdown()` 先上报事件，再通过 `FS_SAFE_IOS_1.FS0B_REQ` 请求 FS0B 断言，然后关闭中断、
  停止喂狗，由 FS26 自行拉低 RSTB/FS0B；启动阶段的关断直接触发功能复位。
- **上电时序**：`SBC_Init()` 在 `Sysctrl_Init()` 末尾、调度器启动前执行；配置必须在 FS26 的 INIT_FS 窗口内完成，
  代码会先读 `FS_STATES` 判断，窗口错过时不会误写 INIT_FS 寄存器。

---

## 4. 硬件假设与上板调试清单

以下默认值来自 FRDM 板所基于的 NXP `S32K3X8EVB-Q289` 参考设计，**上板前请对照 UM12541 原理图确认**：

| 信号 | 默认引脚（SIUL2 MSCR 编号） | 配置宏 |
| --- | --- | --- |
| LPSPI0_PCS0 | PTB0（32） | `SBC_CFG_LPSPI_PIN_PCS0` |
| LPSPI0_SOUT | PTB1（33） | `SBC_CFG_LPSPI_PIN_SOUT` |
| LPSPI0_SCK | PTC8（72） | `SBC_CFG_LPSPI_PIN_SCK` |
| LPSPI0_SIN | PTC9（73） | `SBC_CFG_LPSPI_PIN_SIN` |
| FCCU_ERR0 | PTA2（2），ALT1 | `SBC_CFG_FCCU_ERR0_PIN` |
| FCCU_ERR1 | PTA3（3），ALT1 | `SBC_CFG_FCCU_ERR1_PIN` |

默认关闭的功能（原因：涉及安全输出/复位/未确认的电源轨，需硬件确认后才能开启）：

1. `SBC_CFG_RSTB_PATH_CHECK`：会主动拉低 RSTB，MCU 会被复位一次。代码用 `RSTB_EVENT` 区分“自检导致的复位”，
   因此不会反复重启；开启前请确认可以接受上电自检复位。
2. `SBC_CFG_FS0B_PATH_CHECK`：会主动断言 FS0B。若板上 FS0B 控制外部负载/电源使能，请先确认其影响。
3. `SBC_CFG_FCCU_ENABLE`：同时打开 MCU FCCU 配置和 FS26 FCCU 对监控。**极性/引脚接错会让 FS26 持续复位 MCU**。
   NXP 参考配置为：S32K3 正常态 EOUT[0:1] = 0:1，故障态 1:0；FS26 侧 `FCCU12_FLT_POL = 1`
   （FCCU1=1 或 FCCU2=0 判为故障），两者必须匹配。
4. `SBC_CFG_ABIST_ON_DEMAND`：对 `SBC_CFG_FS26_ABIST2_MASK` 选中的稳压器执行 ABIST on demand。
   默认关闭，因为未使用的稳压器可能让 ABIST 失败并触发关断；确认板上实际使用的电源轨后再打开。

建议上板顺序：

1. 保持三个开关为 `STD_OFF`，编译烧录，确认 CLI 能打印 `[SBC] event:` 且系统不重启；
   用示波器确认 LPSPI0 的 PCS/SCK/SOUT 波形（4 字节、约 1 MHz、32 个时钟）。
2. 通过调试器查看 `SBC_GetStatus()`：`fsStates` 应进入 `NORMAL_FS (0x0B)`，`faultErrCounter` 为 0。
3. 打开 `SBC_CFG_FS0B_PATH_CHECK`，确认自检通过且 FS0B 被重新释放。
4. 确认 FCCU 引脚后打开 `SBC_CFG_FCCU_ENABLE`，检查 `SBC_Fccu_CheckConfig()` 返回 `E_OK`，
   并确认 FS26 的 `FS_DIAG_SAFETY2.FCCU1_RT/FCCU2_RT` 与 MCU EOUT 极性一致（无故障时 0/1）。
5. 最后打开 `SBC_CFG_RSTB_PATH_CHECK`，验证上电自检复位一次后系统正常启动。

---

## 5. 编译验证

本机使用 S32DS GCC 10.2 对新增源文件做了编译和整工程链接验证（临时目录，不改变工程产物）：

- 5 个新增 `.c`（含 `sbc_cli.c`）：`-Wall -Wextra -pedantic` 编译无警告、无错误；
- 与工程现有全部 `.o` 链接成功，生成约 119 KB 的测试 ELF，`SBC_Init`/`SBC_MainFunction`/`SBC_ReportEvent`
  等符号均正确解析（`SBC_ReportEvent` 为弱符号）。

在 S32DS 中构建时：`.cproject` 已加入 `Drivers_LX/Sbc` 的头文件路径和源目录，打开工程后先
`Refresh`（或 `Clean`）一次，让 CDT 重新生成 `Debug_FLASH` 下的 makefile，再执行 `Build`。

> 未在真实硬件上运行：SPI 引脚、FS26 初始化时序和 FCCU 极性仍需按第 4 节上板确认。

---

## 6. 对外 API

| API | 用途 |
| --- | --- |
| `void SBC_Init(void)` | 上电初始化 + 全部启动自检（已在 `Sysctrl_Init()` 中调用） |
| `void SBC_MainFunction(void)` | 10 ms 周期监控（已在 `OSTask_10ms` 中调用） |
| `void SBC_Shutdown(SBC_EventType reason, uint16 detail)` | 进入安全状态并停止喂狗 |
| `Std_ReturnType SBC_GetStatus(SBC_StatusType *pStatus)` | 读取状态快照（状态机、最近事件、故障计数器等） |
| `Std_ReturnType SBC_ReadRegister(boolean isFailSafe, uint8 addr, uint16 *pData)` | 调试用寄存器读取 |
| `Std_ReturnType SBC_WriteRegister(boolean isFailSafe, uint8 addr, uint16 data)` | 调试用寄存器写入（绕过安全检查） |
| `const char *SBC_GetEventName(SBC_EventType event)` | 事件名称，供日志/CLI 使用 |
| `void SBC_ReportEvent(SBC_EventType event, uint16 detail)` | 弱函数，应用层覆盖后把事件发到 CAN |

示例：

```c
SBC_StatusType status;
if (E_OK == SBC_GetStatus(&status))
{
    CLI_Printf("SBC state=%d fsStates=0x%02X faults=%u\r\n",
               (int)status.state, (unsigned)status.lastStates,
               (unsigned)status.faultErrCounter);
}
```

---

## 7. CLI 调试命令（`sbc`）

`cli.c` 的命令表里注册了 `sbc`，串口终端（LPUART6）直接输入即可；命令名支持前缀，例如 `s`
或 `sb` 也能进入 `sbc`。地址和值都是十六进制，`0x` 可省略。

### 7.1 命令一览

| 命令 | 作用 | 对应需求 |
| --- | --- | --- |
| `sbc` / `sbc help` | 列出全部子命令 | — |
| `sbc status` | 模块状态、FS26 状态机、复位原因、看门狗计数、GRL/SAFE_IO/电源轨/温度摘要 | 001/002/009/012/016 |
| `sbc diag` | 解码 `DIAG_SAFETY1/2`、`GRL_FLAGS`、`SAFE_IOS_1` | 001/002/003/008/010/018/019 |
| `sbc fccu` | FS26 `FCCU_CFG`/极性/滤波、MCU FCCU 校验、FCCU 诊断位 | 005/006/007/017 |
| `sbc dump` | 关键寄存器表（主寄存器 + fail-safe 寄存器） | 学习/调试 |
| `sbc reg <m\|f> <adr>` | 读一个寄存器 | 学习/调试 |
| `sbc write <m\|f> <adr> <val> now` | 写一个寄存器（两步确认，第二次带 `now` 才执行） | 学习/调试 |
| `sbc wd` | 看门狗 token、下一次应答、刷新/窗口参数 | 004/013/015 |
| `sbc rails` | 电源轨 `OVUV_REG_STATUS` | 014 |
| `sbc temp` | 各稳压器过温标志 `TSD_FLG` | 020 |

`m` = 主寄存器映射，`f` = fail-safe 寄存器映射；地址范围 0x00…0x1F。

### 7.2 示例

```text
cli> sbc status
SBC module: RUN, init=done, RSTB reset=no, events=1
Last event: reset cause RSTB (0x0000)
FS26      : dev=0x01C0 prog=0x1234 state=NORMAL_FS(0x0B)
Counters  : FLT_ERR_CNT=0 SPI_ERR=0 token=0x5AB2
GRL flags : 0x0000 BIST=ok OVUV=ok IO=ok WD=ok COM=ok
Safe IO   : RSTB req=0 diag=0 event=0 | FS0B req=0 sns=high diag=0
Rails/temp: OVUV=0x0000 TSD=0x00

cli> sbc reg f 12
F[0x12] = 0x0000  (raw frame 0xA40000xx)

cli> sbc wd
Watchdog : challenger, refresh every 40 ms, window 64 ms, recovery 64 ms
Token    : 0x5AB2 -> next answer 0xA54D
Note     : the 10 ms task refreshes automatically; a manual FS_WD_ANSWER
           write outside the open window is counted as a bad refresh.

cli> sbc write f 14 0038
Caution: a direct write can assert FS0B/RSTB or break the watchdog.
Append 'now' to execute: sbc write <m|f> <adr> <val> now

cli> sbc write f 14 0038 now
Writing F[0x14] = 0x0038 ... OK
```

### 7.3 建议的学习路径

1. `sbc status`：确认模块为 `RUN`、FS26 进入 `NORMAL_FS`，认识状态机和计数器；
2. `sbc dump`：对照 [sbc_fs26_regs.h](sbc_fs26_regs.h) 熟悉寄存器布局；
3. `sbc diag`：理解 `GRL_FLAGS`（故障分组）和 `DIAG_SAFETY1/2`（SPI、BIST、FCCU、看门狗刷新）；
4. `sbc wd` + `sbc reg f 0E`：观察挑战看门狗 token，理解“token → 应答”的算法（实现见 `SbcFs26_WdComputeAnswer`）；
5. `sbc write f 14 0038 now`：清除 SPI 诊断位（W1C），观察 `sbc diag` 的变化；
6. `sbc rails` / `sbc temp`：对应 SSR-SbcMon-014/020 的监控对象；
7. 最后再研究 `sbc fccu` 与 `sbc_cfg.h` 里默认关闭的 FCCU/路径自检开关。

### 7.4 注意事项

- `sbc write` 绕过模块的所有安全检查。写 `0x11`（RELEASE_FS0B_FS1B）、`0x12`（SAFE_IOS_1）等寄存器
  可能立即拉低 FS0B/RSTB；写 INIT_FS 寄存器在运行阶段会被 FS26 拒绝，并置 SPI REQ 错误位。
- 打印内容存放在 CLI 输出队列中（已从 256 扩到 1024 字节），一条长输出约 0.3 s 打完；
  连续快速输入命令时请等提示符出现后再输入。
- `sbc` 命令运行在 10 ms 任务里，单条命令最多做约 20 次 SPI 读（`sbc dump`），耗时 < 2 ms，
  不会影响看门狗刷新节拍。

