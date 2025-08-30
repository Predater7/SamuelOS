#!/bin/bash

set -e

echo "=== SamuelOS System编译开始 ==="

# 创建构建目录
mkdir -p build

# 编译引导扇区
echo "编译引导扇区..."
nasm -f bin boot/boot.asm -o build/boot.bin

# 编译内核入口
echo "编译内核入口..."
nasm -f elf32 boot/kernel_entry.asm -o build/kernel_entry.o

# 编译C源文件
echo "编译内核..."
gcc -m32 -c src/kernel.c -o build/kernel.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector -nostdlib -fno-pic -fno-pie

echo "编译键盘支持..."
gcc -m32 -c src/keyboard.c -o build/keyboard.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector -nostdlib -fno-pic -fno-pie

echo "编译文件系统..."
gcc -m32 -c src/filesystem.c -o build/filesystem.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector -nostdlib -fno-pic -fno-pie


echo "编译Shell..."
gcc -m32 -c src/shell.c -o build/shell.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector -nostdlib -fno-pic -fno-pie

# 链接内核
echo "链接内核..."
ld -m elf_i386 -Ttext 0x1000 build/kernel_entry.o build/kernel.o build/keyboard.o build/filesystem.o build/shell.o -o build/kernel.bin --oformat binary

# 创建操作系统镜像
echo "创建操作系统镜像..."
cat build/boot.bin build/kernel.bin > build/os-image.bin

echo "=== 编译完成! ==="
echo "使用以下命令运行:"
echo "qemu-system-i386 -fda build/os-image.bin"
