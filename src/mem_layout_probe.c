#include "stdio.h"
#include "stdlib.h"

int g_init_val=0x12345678;
int g_uinit_val;

char g_big_arr[65536]={1};
const int g_const_val=42;

void probe_stack(int level){
    int local_var=level;
    printf("[stack] level %d local_var addr = %p\n", level, (void *)&local_var);
    if (level < 3) {
        probe_stack(level + 1);
    }
}
int main(int argc,char *argv[]){
    probe_stack(1);
    if(argc >1)g_init_val=atoi(argv[1]);
    char stack_buf[64]={0};
    const char *str_lit = "TrackA_Stream";
    void *p1 = malloc(128);
    void *p2 = malloc(128);
    void *p_big = malloc(2 * 1024 * 1024);
    if (!p1 || !p2 || !p_big) {
        free(p1);
        free(p2);
        free(p_big);
        return 1;};
    printf("=== 1. Code (.text) ===\n");
    printf("[.text]  main               = %p\n", (void *)main);
    printf("[.text]  probe_stack        = %p\n", (void *)probe_stack);

    printf("\n=== 2. Read-Only (.rodata) ===\n");
    printf("[.rodata] g_const_val       = %p\n", (void *)&g_const_val);
    printf("[.rodata] str_lit content   = %p\n", (void *)str_lit);

    printf("\n=== 3. Initialized Data (.data) ===\n");
    printf("[.data]  g_init_val         = %p (val = %d)\n", (void *)&g_init_val, g_init_val);

    printf("\n=== 4. Uninitialized BSS (.bss) ===\n");
    printf("[.bss]   g_uninit_val       = %p\n", (void *)&g_uinit_val);
    printf("[.bss]   g_big_arr          = %p\n", (void *)g_big_arr);

    printf("\n=== 5. Heap & mmap ===\n");
    printf("[heap]   p1 (128B)          = %p\n", p1);
    printf("[heap]   p2 (128B)          = %p\n", p2);
    printf("[mmap]   p_big (2MB)        = %p\n", p_big);

    printf("\n=== 6. Stack ===\n");
    printf("[stack]  main stack_buf     = %p\n", (void *)stack_buf);
    probe_stack(1);

    // 挂起进程不退出，方便去另一个终端查 /proc/<PID>/maps
    printf("\nPress Enter to exit (PID check ready)...\n");
    getchar();

    // 唤醒后再看一眼 g_init_val 有没有被另一个同地址进程篡改
    printf("After wake up: g_init_val   = %p (val = %d)\n", (void *)&g_init_val, g_init_val);

    // 释放所有堆内存，确保今晚 Valgrind 检测 0 泄漏
    free(p1);
    free(p2);
    free(p_big);    
    return 0;
}