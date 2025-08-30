[org 0x7c00]

KERNEL_OFFSET equ 0x1000

    ; 设置堆栈
    mov bp, 0x9000
    mov sp, bp
    
    ; 保存启动盘号
    mov [BOOT_DRIVE], dl

    ; 显示启动消息
    mov bx, MSG_REAL_MODE
    call print
    call print_nl

    ; 加载内核
    call load_kernel

    ; 切换到保护模式
    call switch_to_pm

    jmp $

; 打印字符串函数
print:
    pusha
.start:
    mov al, [bx]
    cmp al, 0
    je .done
    mov ah, 0x0e
    int 0x10
    add bx, 1
    jmp .start
.done:
    popa
    ret

; 打印换行函数
print_nl:
    pusha
    mov ah, 0x0e
    mov al, 0x0a
    int 0x10
    mov al, 0x0d
    int 0x10
    popa
    ret

; 磁盘读取函数
disk_load:
    pusha
    push dx

    mov ah, 0x02    ; BIOS读取扇区功能
    mov al, dh      ; 要读取的扇区数
    mov cl, 0x02    ; 从第2个扇区开始读取
    mov ch, 0x00    ; 柱面0
    mov dh, 0x00    ; 磁头0
    mov dl, [BOOT_DRIVE]  ; 确保使用正确的驱动器号

    int 0x13        ; BIOS磁盘中断
    jc disk_error   ; 如果出错跳转

    pop dx
    cmp al, dh      ; 检查是否读取了正确数量的扇区
    jne sectors_error
    popa
    ret

disk_error:
    mov bx, DISK_ERROR
    call print
    call print_nl
    jmp disk_loop

sectors_error:
    mov bx, SECTORS_ERROR
    call print
    call print_nl

disk_loop:
    jmp $

; 加载内核函数
load_kernel:
    mov bx, MSG_LOAD_KERNEL
    call print
    call print_nl

    mov bx, KERNEL_OFFSET   ; 内核加载地址
    mov dh, 15              ; 减少读取扇区数，避免读取过多
    mov dl, [BOOT_DRIVE]    ; 启动盘
    call disk_load
    ret

; GDT表定义
gdt_start:
    ; 空描述符
    dd 0x0
    dd 0x0

gdt_code:
    ; 代码段描述符
    dw 0xffff       ; 段限制 0-15位
    dw 0x0          ; 段基址 0-15位
    db 0x0          ; 段基址 16-23位
    db 10011010b    ; 访问字节
    db 11001111b    ; 标志位 + 段限制 16-19位
    db 0x0          ; 段基址 24-31位

gdt_data:
    ; 数据段描述符
    dw 0xffff       ; 段限制 0-15位
    dw 0x0          ; 段基址 0-15位
    db 0x0          ; 段基址 16-23位
    db 10010010b    ; 访问字节
    db 11001111b    ; 标志位 + 段限制 16-19位
    db 0x0          ; 段基址 24-31位

gdt_end:

; GDT描述符
gdt_descriptor:
    dw gdt_end - gdt_start - 1  ; GDT大小
    dd gdt_start                ; GDT起始地址

; 段选择器常量
CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

; 切换到保护模式
switch_to_pm:
    cli                     ; 关闭中断
    lgdt [gdt_descriptor]   ; 加载GDT

    mov eax, cr0
    or eax, 0x1            ; 设置PE位
    mov cr0, eax

    jmp CODE_SEG:init_pm   ; 远跳转到32位代码

[bits 32]
init_pm:
    ; 初始化段寄存器
    mov ax, DATA_SEG
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    
    ; 设置新的堆栈
    mov ebp, 0x90000
    mov esp, ebp

    call BEGIN_PM

BEGIN_PM:
    call KERNEL_OFFSET      ; 调用内核
    jmp $

; 数据区
MSG_REAL_MODE db "Starting MyOS...", 0
MSG_LOAD_KERNEL db "Loading kernel...", 0
DISK_ERROR db "Disk error!", 0
SECTORS_ERROR db "Sector error!", 0
BOOT_DRIVE db 0

; 引导扇区结束标志
times 510 - ($-$$) db 0
dw 0xaa55
