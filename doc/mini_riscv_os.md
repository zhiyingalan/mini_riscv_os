[TOC]

# Mini RISC-V OS

一个极简的 RISC-V 操作系统原型，旨在演示 RISC-V 架构下从机器模式（Machine Mode）到 supervisor 模式（Supervisor Mode）的特权级切换过程。本项目适合作为学习 RISC-V 特权架构、SBI（Supervisor Binary Interface）规范以及操作系统启动流程的入门参考。

## 项目简介

本项目的核心目标是实现一个最小化的 Bootloader (SBI 实现)，完成以下任务：
1. **初始化硬件状态**：配置 `mstatus`、`mepc` 等关键 CSR 寄存器。
2. **特权级切换**：通过 `mret` 指令从 M-mode 安全地跳转到 S-mode。
3. **固件加载**：模拟加载并跳转到内核固件地址。

当前版本仅实现了最基础的特权级上下文切换，未包含内存管理、中断处理或多任务调度，保持了代码的极致简洁。后续功能会逐步完善。

## 环境依赖

在开始之前，请确保你的开发环境中安装了以下工具：

*   **QEMU**: 须使用 **4.2.1** 版本。其他版本可能在 CSR 行为或硬件模拟上存在差异。
    *   如果你使用的是 Ubuntu/Debian，可能需要从源码编译或寻找特定版本的包。
*   **RISC-V GCC 工具链**: 支持 `riscv64-linux-gnu-` 前缀的交叉编译器。
*   **GDB**: 使用 **gdb-multiarch**，以支持多架构调试。



## 如何编译

在项目根目录下执行以下命令即可编译 SBI 和 Kernel：

```bash
make
```

编译成功后，你将看到生成的二进制文件`myos.bin` `myos.elf`和`mysbi.bin` `mysbi.elf`

## 如何运行

参考下文**如何开启 GDB 调试**

## 如何开启 GDB 调试

为了方便底层调试，我们推荐结合 QEMU 的 GDB Server 功能和 `gdb-multiarch` 进行联合调试。

### 1. 启动 QEMU 并等待 GDB 连接

在终端中进入mini_riscv_os根目录下，运行以下命令

```bash
make debug
```

此时 QEMU 会启动但处于暂停状态，等待 GDB 连接。

### 2. 启动 GDB Multiarch

打开另一个终端窗口，进入mini_riscv_os根目录下，启动 `gdb-multiarch`：

```bash
gdb-multiarch 
```

### 3. 在 GDB 中执行以下命令

```gdb
tui enable
tui new-layout riscv_4win regs 40 src 40 asm 40 cmd 20
layout riscv_4win
focus cmd
tui reg all
refresh
file myos.elf
add-symbol-file mysbi.elf 0x80000000
target remote localhost:1234
b _start
b kernel_main
c
```

或者合并2，3步骤：

将上面GDB命令保存为文件如`gdb_debug_riscv_os.gdb`，通过命令来快捷执行

```
gdb-multiarch -x gdb_debug_riscv_os.gdb
```



## 核心代码解析

### 特权级切换逻辑 sbi/sbi_main.c

核心逻辑在于配置 `mstatus` 寄存器：
1. 设置 `MPIE` (Machine Previous Interrupt Enable) 为 0，关闭中断。
2. 设置 `MPP` (Machine Previous Privilege) 为 **PRV_S**，指定 `mret` 后进入 Supervisor 模式。
3. 配置 `mepc` 为内核入口地址。
4. 执行 `mret` 指令完成切换。

## 贡献指南

欢迎提交 Issue 和 Pull Request！如果你发现了 Bug 或有更好的实现建议，请随时联系。
