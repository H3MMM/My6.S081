#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char* argv[]) { 
    if(argc < 2) {
        printf("Invaild number of arguments\n");
        exit(1);
    }
    char *newargv[64];
    //argv[0]是程序名xargs
    for(int i = 1; i < argc; i++) {
        newargv[i - 1] = argv[i];
    }

    char buf[64];
    char c;
    int i;
    int n;

    while (1) {
        i = 0;
        while ((n = read(0, &c, 1)) == 1) {
            if (c == '\n')
                break;
            buf[i++] = c;
        }
    
        if (n == 0 && i == 0)
            break;   // 没有更多输入了
    
        //每次读取到一行，则：
        buf[i] = '\0';
        int base = argc - 1; //因为argc里面有一个xargs
        newargv[base] = buf;
        newargv[base + 1] = 0;
        int pid = fork();
        if(pid == 0) {
            exec(newargv[0], newargv);
            exit(0);
        } else if(pid > 0) {
            wait(0);
        } else {
            printf("fork error\n");
            exit(1);
        }
    }
    exit(0);
}