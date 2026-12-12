# ST Music

FK743M2-IIT6 裸机启动与 FreeRTOS 演示。固件入口位于 [stm32h743.ioc](firmware/stm32h743/stm32h743.ioc)，应用入口为 [app_run](firmware/stm32h743/App/app.cpp)。

## Windows 离线构建

用 VS Code 打开仓库根目录，安装推荐扩展。按 Ctrl+Shift+B 构建 Debug，或通过“运行任务”选择其他配置。切换代码索引时在 CMake Tools 中选择对应的配置预设。

在仓库根目录用 PowerShell 运行以下命令也可构建和验收。

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools/build.ps1 Debug
powershell -NoProfile -ExecutionPolicy Bypass -File tools/build.ps1 Release-RTOS
powershell -NoProfile -ExecutionPolicy Bypass -File tests/verify.ps1
```

默认使用 %LOCALAPPDATA%/stm32cube/bundles 下的 CMake 4.4.3+st.1、Ninja 1.13.2+st.1、gnu-tools-for-stm32 15.3.1+st.1。工具位置由 tools/build.ps1、CMakePresets.json、.vscode/settings.json 和 tests/verify.ps1 指定。编译无需修改全局 PATH。HAL、CMSIS 和 FreeRTOS 10.6.2 源码来自 STM32CubeH7 V1.13.1，许可证随源文件保留。

| Preset | 模式 | 优化 |
| --- | --- | --- |
| Debug | 裸机 | -Og -g3 |
| Release | 裸机 | -O3 |
| Debug-RTOS | FreeRTOS | -Og -g3 |
| Release-RTOS | FreeRTOS | -O3 |

产物位于 firmware/stm32h743/build/对应预设目录，包含 stm32h743.elf、.bin、.hex、.map 和 compile_commands.json。链接后显示各内存区域占用。构建脚本加 -Clean 可先清理该配置。

## 修改工程

使用 STM32CubeMX 6.19.0 打开 .ioc，保持 CMake、固件包版本及 Keep User Code 设置，原地 Generate Code。检查 git diff 并运行 tests/verify.ps1。Core 中的手写代码只放在 USER CODE 区域。cmake/stm32cubemx 由生成器维护，应用源文件在顶层 CMakeLists.txt 注册。

- App 通过 C 接口启动 C++17，BSP 封装 LED、串口、DWT 和故障记录。
- RTOS 使用独立内核和配置。TIM6 驱动 HAL 毫秒计时，SysTick、PendSV、SVC 由 FreeRTOS 端口接管。请保持 CubeMX 对这三个处理函数的生成关闭。
- Audio/notify.h 仅供 RTOS 任务上下文使用。未来的常驻音频任务先注册自身，再用 ulTaskNotifyTake 等待通知。未注册时 audio_notify 返回 0。当前不启动采集。
- DSP、Protocol、ESP32-S3、hardware 和 assets 为后续开发预留。本地资料目录不纳入版本控制。

[查看离线验收结果和上板清单](docs/acceptance.md)
