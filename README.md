# BetterM1-Firmware

小蚁 M1 自研相机固件的产品仓库，负责启动布局、应用、服务和界面。公共驱动来自 [BetterM1-SDK](https://github.com/XiaoyiM1-reverse/BetterM1-SDK)，与 [YILoader](https://github.com/XiaoyiM1-reverse/YILoader/blob/main/docs/MAIN-ELF.md) 通过 ELF32 和启动契约衔接，无相互源码依赖。

**当前仅供离线构建和装载器测试。请勿上机、刷写或改名为 M1PLUS.BIN。** 暂用模型地址：向量和入口在 0，代码从 0x2000 开始，栈预留 4 KiB。假设已装载静态段、RAM 可用且 CPU 处于特权 ARM 状态。入口设置 SVC 栈并清零 BSS，`main` 调用 SDK 的计数回绕算法将 `boot_marker` 置 1，返回后停在 `halt`。未初始化设备、缓存或看门狗，未验收 IPL 兼容性。

## 构建

需要 CMake 3.21+、Ninja、Git、Arm GNU Toolchain（`arm-none-eabi-gcc` 和 binutils）。默认首次配置通过 FetchContent 获取固定提交的 SDK：

```sh
cmake --preset arm-release
cmake --build --preset arm-release
arm-none-eabi-readelf -hl build/arm-release/MAIN.ELF
```

联合开发时将 SDK 与本仓库并列，直接复用本地源码。另一个位置可在配置命令追加 `-DFETCHCONTENT_SOURCE_DIR_BETTERM1_SDK=/absolute/path/to/BetterM1-SDK`。

```sh
cmake --preset arm-local
cmake --build --preset arm-local
```

各自输出 `build/<预设名>/MAIN.ELF` 与 `MAIN.map`。CI 使用全新 `arm-release` 构建目录。两种预设均为 ARM926EJ-S、ARM 指令集、软浮点裸机配置。
