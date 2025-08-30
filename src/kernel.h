#ifndef KERNEL_H
#define KERNEL_H

#include <stddef.h>
#include <stdint.h>

// 基础I/O函数
uint8_t inb(uint16_t port);
void outb(uint16_t port, uint8_t data);

// 显示函数
void terminal_initialize(void);
void print_char(char c);
void print_string(const char* str);
void print_line(const char* str);
void clear_screen(void);
void update_cursor(int x, int y);
void print_int(int value);
void set_text_color(int fg, int bg);

// 键盘函数
void keyboard_init(void);
char keyboard_getchar(void);
char keyboard_getchar_nowait(void);  // 非阻塞版本

// 字符串函数
int strcmp(const char* str1, const char* str2);
size_t strlen(const char* str);
char* strcpy(char* dest, const char* src);
void* memset(void* ptr, int value, size_t size);
void* memcpy(void* dest, const void* src, size_t size);
int simple_atoi(const char* str);

// 文件系统函数
void fs_init(void);
int fs_create_file(const char* filename, const char* content);
int fs_read_file(const char* filename, char* buffer, int buffer_size);
int fs_delete_file(const char* filename);
void fs_list_files(void);
int fs_file_exists(const char* filename);

// Shell函数
void shell_init(void);
void shell_run(void);

#endif
