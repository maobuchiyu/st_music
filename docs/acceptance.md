# 第一阶段验收记录

2026-12-12 在 Windows 上使用 CubeMX 6.19.0、STM32CubeH7 V1.13.1、Arm GCC 15.3.1 执行。未连接实物。

## 离线结果

完整工程用 CubeMX 重新加载并原地生成后，git diff 为空。tests/verify.ps1 对四套配置分别清理、编译、链接，并检查输出文件、向量、启动顺序、构造函数、内存和 VFP 参数 ABI。四套均通过，无编译警告。

| 配置 | Flash 字节 | DTCM 字节 |
| --- | ---: | ---: |
| Debug | 18,984 | 9,920 |
| Release | 19,380 | 9,920 |
| Debug-RTOS | 23,068 | 26,584 |
| Release-RTOS | 24,180 | 26,584 |

链接脚本将向量表置于 0x08000000，Flash 容量 2 MiB。初始 MSP 为 0x20020000。DTCM 共 128 KiB，表中包括 8 KiB 主栈和 1 KiB 最小堆预留，RTOS 版本还包含 heap_4 的 16 KiB 内存池。LED 和 Monitor 任务栈分别为 256 和 384 个 32 位字，从池中分配。实际峰值需实测。AXI SRAM、D2、D3 和 ITCM 当前未分配。

启动文件依次调用 SystemInit、__libc_init_array、main。脚本核对 BIN 中的复位、HardFault、TIM6_DAC 向量及 RTOS 三个异常入口，并检查 .init_array 中的应用构造函数。C11 和 C++17 均使用 Cortex-M7、Thumb、fpv5-d16 和 hard-float。运行时检查构造标志、CPACR、DWT 计数及 HAL 报告的时钟。故障停机后可通过 SWD 查看 fault_file、fault_line 和 fault_exception。

## 上板待测

- [ ] 确认板号、供电、25 MHz 晶振和芯片修订版支持目标频率。经 PA13/PA14 使用 SWD 连接，先测试裸机 Debug。未绑定下载器。
- [ ] 验证 LDO、VOS0、PLL1 锁定。25 MHz ÷ 5 × 192 ÷ 2 得到 480 MHz，HCLK 为 240 MHz，四路 APB 为 120 MHz。核对 I-Cache 开、D-Cache 关、NVIC 分组 4。对照外部计时验证 TIM6 的 1 ms 节拍与 DWT 增量，32 位周期计数约 8.95 秒回绕，短区间用无符号减法。
- [ ] 测量 PH7 初始化高电平、推挽输出、每 500 ms 翻转一次，确认板载 LED 极性和完整周期 1 秒。
- [ ] 核对 USART1 PA9 TX、PA10 RX，115200 8N1，复位后检查 ST MUSIC、MCU、板号、480/240 MHz、FPU、音频未初始化及 Ready。启动横幅在调度器启动前输出。
- [ ] 测试两个 RTOS 配置。检查 LED 周期、monitor_status 每秒更新、剩余堆和两任务栈历史最低余量。确认 SysTick 和 TIM6 独立运行，长时间无断言或栈溢出。
- [ ] 确认 SAI、I²C、SDMMC、ADC、USB、ESP32 通信保持未初始化。

## 下一阶段

准备带采样率和峰值记录的吉他干声 WAV 与箱体 IR，先在电脑端逐级测试过载、箱头、均衡、箱体卷积。保留旁路对照，检查削波、块边界和延迟。板卡到位后再接音频模块，测量实时负载。
