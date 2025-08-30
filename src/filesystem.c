#include "kernel.h"

#define MAX_FILES 32
#define MAX_FILENAME 32
#define MAX_CONTENT 512

typedef struct {
    char filename[MAX_FILENAME];
    char content[MAX_CONTENT];
    int is_used;
} file_t;

static file_t files[MAX_FILES];

void fs_init(void) {
    // 初始化文件系统
    for (int i = 0; i < MAX_FILES; i++) {
        files[i].is_used = 0;
        memset(files[i].filename, 0, MAX_FILENAME);
        memset(files[i].content, 0, MAX_CONTENT);
    }
    
    // 创建一些示例文件
    fs_create_file("readme.txt", "Welcome to SamuelOS File System!");
    fs_create_file("hello.txt", "Hello, World! This is a test file.");
    fs_create_file("info.txt", "SamuelOS has a simple file system with basic commands.");
}

int fs_create_file(const char* filename, const char* content) {
    if (strlen(filename) >= MAX_FILENAME) {
        return -1; // 文件名太长
    }
    
    // 检查文件是否已存在
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].is_used && strcmp(files[i].filename, filename) == 0) {
            return -2; // 文件已存在
        }
    }
    
    // 查找空闲位置
    for (int i = 0; i < MAX_FILES; i++) {
        if (!files[i].is_used) {
            files[i].is_used = 1;
            strcpy(files[i].filename, filename);
            
            // 复制内容（截断如果太长）
            size_t content_len = strlen(content);
            if (content_len >= MAX_CONTENT) {
                memcpy(files[i].content, content, MAX_CONTENT - 1);
                files[i].content[MAX_CONTENT - 1] = '\0';
            } else {
                strcpy(files[i].content, content);
            }
            
            return 0; // 成功
        }
    }
    
    return -3; // 没有空间
}

int fs_read_file(const char* filename, char* buffer, int buffer_size) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].is_used && strcmp(files[i].filename, filename) == 0) {
            size_t content_len = strlen(files[i].content);
            size_t copy_len = (content_len < buffer_size - 1) ? content_len : buffer_size - 1;
            
            memcpy(buffer, files[i].content, copy_len);
            buffer[copy_len] = '\0';
            
            return copy_len;
        }
    }
    
    return -1; // 文件未找到
}

int fs_delete_file(const char* filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].is_used && strcmp(files[i].filename, filename) == 0) {
            files[i].is_used = 0;
            memset(files[i].filename, 0, MAX_FILENAME);
            memset(files[i].content, 0, MAX_CONTENT);
            return 0; // 成功
        }
    }
    
    return -1; // 文件未找到
}

void fs_list_files(void) {
    int count = 0;
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].is_used) {
            print_string(files[i].filename);
            print_string("  (");
            
            // 显示文件大小
            int size = strlen(files[i].content);
            if (size < 10) {
                print_char('0' + size);
            } else if (size < 100) {
                print_char('0' + (size / 10));
                print_char('0' + (size % 10));
            } else {
                print_string("99+");
            }
            
            print_line(" bytes)");
            count++;
        }
    }
    
    if (count == 0) {
        print_line("No files found.");
    }
}

int fs_file_exists(const char* filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].is_used && strcmp(files[i].filename, filename) == 0) {
            return 1;
        }
    }
    return 0;
}
