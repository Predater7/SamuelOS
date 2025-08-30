#include "kernel.h"

#define MAX_INPUT 128
#define MAX_ARGS 8

static char input_buffer[MAX_INPUT];

// 解析命令行参数
static int parse_args(char* input, char** args) {
    int argc = 0;
    char* current = input;
    
    while (*current && argc < MAX_ARGS - 1) {
        // 跳过空格
        while (*current == ' ') current++;
        if (*current == '\0') break;
        
        // 找到参数开始
        args[argc++] = current;
        
        // 找到参数结束
        while (*current && *current != ' ') current++;
        if (*current) {
            *current = '\0';
            current++;
        }
    }
    
    args[argc] = NULL;
    return argc;
}

void shell_init(void) {
    clear_screen();
    
    // 系统信息装饰框
    print_line("===============================================");
    print_line("|                 SamuelOS v1.0               |");
    print_line("|          Advanced Microkernel OS            |");
    print_line("===============================================");
    print_line("");
    print_line("System boot completed successfully!");
    print_line("");
    print_line("Type 'help' for available commands");
    print_line("===============================================");
    print_line("");
}

void shell_run(void) {
    while (1) {
        print_string("SamuelOS> ");
        
        // 读取输入
        int pos = 0;
        while (1) {
            char c = keyboard_getchar();
            
            if (c == '\n') {
                input_buffer[pos] = '\0';
                print_char('\n');
                break;
            } else if (c == '\b') {
                if (pos > 0) {
                    pos--;
                    print_char('\b');
                    print_char(' ');
                    print_char('\b');
                }
            } else if (c >= 32 && c <= 126 && pos < MAX_INPUT - 1) {
                input_buffer[pos++] = c;
                print_char(c);
            }
        }
        
        if (pos == 0) continue;
        
        // 解析命令
        char* args[MAX_ARGS];
        int argc = parse_args(input_buffer, args);
        
        if (argc == 0) continue;
        
        // 执行命令
        if (strcmp(args[0], "help") == 0) {
            print_line("Available commands:");
            print_line("  help        - Show this help");
            print_line("  clear       - Clear screen");
            print_line("  ls          - List files");
            print_line("  cat <file>  - Display file content");
            print_line("  create <file> <content> - Create file with content");
            print_line("  rm <file>   - Delete file");
            print_line("  echo <text> - Display text");
            
        } else if (strcmp(args[0], "clear") == 0) {
            clear_screen();
            
        } else if (strcmp(args[0], "ls") == 0) {
            fs_list_files();
            
        } else if (strcmp(args[0], "cat") == 0) {
            if (argc < 2) {
                print_line("Usage: cat <filename>");
            } else {
                char buffer[513];
                int result = fs_read_file(args[1], buffer, sizeof(buffer));
                if (result >= 0) {
                    print_line(buffer);
                } else {
                    print_string("File not found: ");
                    print_line(args[1]);
                }
            }
            
        } else if (strcmp(args[0], "create") == 0) {
            if (argc < 3) {
                print_line("Usage: create <filename> <content>");
            } else {
                // 合并所有内容参数
                char content[256] = "";
                for (int i = 2; i < argc; i++) {
                    if (i > 2) {
                        strcpy(content + strlen(content), " ");
                    }
                    strcpy(content + strlen(content), args[i]);
                }
                
                int result = fs_create_file(args[1], content);
                if (result == 0) {
                    print_string("Created file: ");
                    print_line(args[1]);
                } else if (result == -1) {
                    print_line("Error: Filename too long");
                } else if (result == -2) {
                    print_line("Error: File already exists");
                } else if (result == -3) {
                    print_line("Error: No space for new file");
                }
            }
            
        } else if (strcmp(args[0], "rm") == 0) {
            if (argc < 2) {
                print_line("Usage: rm <filename>");
            } else {
                int result = fs_delete_file(args[1]);
                if (result == 0) {
                    print_string("Deleted file: ");
                    print_line(args[1]);
                } else {
                    print_string("File not found: ");
                    print_line(args[1]);
                }
            }
            
        } else if (strcmp(args[0], "echo") == 0) {
            for (int i = 1; i < argc; i++) {
                print_string(args[i]);
                if (i < argc - 1) print_char(' ');
            }
            print_char('\n');
            
        } else {
            print_string("Unknown command: ");
            print_string(args[0]);
            print_line(". Type 'help' for available commands.");
        }
    }
}
