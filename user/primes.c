#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAXBYTE (4)

void filter(int fd) {
    int n;
    if(read(fd,&n,sizeof(n)) == 0) {
        //读完了，没有数了
        close(fd);
        //直接exit，不需要执行后面的filter逻辑
        exit(0); 
    }
    printf("prime %d\n", n);
    int child[2];
    pipe(child);
    int pid = fork();
    if(pid == 0) {
        close(child[1]);  //filter要读，要关闭写端口
        filter(child[0]); //子进程递归调用filter,每次都读第一个数(肯定是质数)来传到管道左边
        exit(0);
    } else if(pid > 0) {
        //父进程继续读剩下的数，判断，如果是质数，传下去，如果不是，舍弃
        int next;
        close(child[0]);
        while(read(fd, &next, sizeof(next)) != 0) {
            if(next % n != 0) {
                //不能整除，是质数，传下去
                write(child[1], &next, sizeof(next));
            }
        }
        close(fd);
        close(child[1]);
        wait(0);
    }else {
        printf("fork error/n");
        exit(1);
    }
}


int main(int argc, int* argv[]) {
    if(argc < 0) {
        printf("Invaild numbers of arguments\n");
        exit(1);
    }
    int arr[34];
    int p[2];
    pipe(p);
    int pid = fork();
    if(pid == 0) {
        close(p[1]);
        filter(p[0]); //子进程递归调用filter,每次都读第一个数(肯定是质数)来传到管道左边
        //不需要close(p[0]),filter里有close(fd)的逻辑
        //wait(0);
    } else if(pid > 0) {
        //父进程依次把2-35推进去
        int curNum = 2;
        close(p[0]);
        for(int i = 0; i < 34; i++) {
            arr[i] = curNum;
            curNum++;
            write(p[1], &arr[i], sizeof(arr[i]));
        }
        close(p[1]);
        wait(0);
    }else {
        printf("fork error/n");
        exit(1);
    }
    exit(0);
}