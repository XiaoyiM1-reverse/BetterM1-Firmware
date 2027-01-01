# BetterM1-Firmware

小蚁 M1 产品固件。仓库只收录正式启动代码、应用、板级集成与构建配置。通用驱动维护在 BetterM1-SDK；实验、模型、测试及运行记录统一维护在 BetterM1-Labs，不作为产品构建依赖。

## 构建

需要 CMake 3.21+、Ninja 和 GNU Arm Embedded 工具链。

```sh
cmake --preset arm-local
cmake --build --preset arm-local
```

默认产物是 ARM926EJ-S 静态库 `libfirmware_core.a`，包含入口、异常记录、CP15 采集、栈保护和应用分派。它不是可启动镜像。

## 板级集成

配置 `-DFW_BOARD_DIR=<目录>` 时，由该目录的 `board.cmake` 为 `firmware` 目标添加板级源文件和所需 SDK 依赖，提供 `int firmware_run(void)`；入口返回后停止。`firmware.ld` 负责入口 `_start`、向量、数据、BSS、栈和保留区布局。当前没有默认板级布局。

装载器负责初始化数据段。启动代码清零 `[__bss_start, __bss_end)`，末尾 32 字节从 `__stack_guard` 开始，`__stack_top` 须 8 字节对齐。`.retained` 位于 BSS 与栈之外；只有 RAM 内容保持时才可恢复先前记录。
