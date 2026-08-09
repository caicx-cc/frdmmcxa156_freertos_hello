# freertos_hello (FRDM-MCXA156)

基于 NXP MCUXpresso SDK 的 FreeRTOS 入门工程, 运行在 **FRDM-MCXA156** 开发板(MCXA156, Cortex-M33).

## 功能

- 创建 `hello_task`：通过 SEGGER RTT 打印 `Hello world`, 并每隔 500ms 翻转 **红色 LED**.
- 自定义 `apps` 模块：创建静态任务 `ADC_Task`, 每隔 200ms 翻转 **蓝色 LED**.
- 创建 `CTimer1_3` 定时器, 通过 PWM 输出控制 **绿色 LED**.
- 使用自研 `log.h`(基于 SEGGER RTT)实现带模块名、时间戳的轻量级日志输出.
- 任务内存全部采用**静态分配**(`freertos_assist.c` 提供 Idle / Timer 任务内存).

## 目录结构

```
apps/             # 自定义应用：任务创建 + 日志 + 静态内存辅助
source/           # 入口 main() 与 hello_task
board/            # 板级初始化、时钟、引脚、外设配置
freertos/         # FreeRTOS 内核源码
RTT-8.58.0/       # SEGGER RTT(日志输出通道)
drivers/          # NXP SDK 外设驱动
Debug/            # 编译输出(make 工程)
```

## 编译

```bash
make -s -j -C Debug all
```

## 烧录 / 调试

- 烧录目标：`frdmmcxa156_freertos_hello_Debug.axf`
- 调试服务器：LinkServer gdbserver(`MCXA156:FRDM-MCXA156`)
- 日志输出：SEGGER RTT Channel 0(RTT Viewer / J-Link RTT 终端)

## 预期现象

1. 板载 LED 交替闪烁(红色 500ms、蓝色 200ms 周期).
2. CTimer1_3 输出 PWM 信号控制 LED_G. 
2. RTT 终端输出：

```
Hello world
App running
```

## 参考

- 官方例程说明：`doc/readme.md`
- 板级说明：`doc/example_board_readme.md`
