#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  // pipe是半双工，就像单向道，所以必须开两个管道
  int p1[2], p2[2]; // p1是子进程的读写，p2是父进程的读写
  char buf[5];

  pipe(p1); 
  pipe(p2);
  int pid = fork();
  // pid为0就是子进程
  // 要用哪条管道，读/写，就关闭对应管道的对应口
  if (pid == 0) {
    // 我想读p1，则关闭p1写端
    close(p1[1]);
    if (read(p1[0], buf, sizeof(buf))) {
      printf("%d: received ", getpid());
      write(1, buf, sizeof(buf));
    } else {
      printf("%d: pipe read failed!\n", getpid());
    }
    close(p2[0]);
    write(p2[1], "pong\n", 5);
    exit(0);
  } else if (pid > 0) {
    close(p1[0]);
    write(p1[1], "ping\n", 5);
    close(p2[1]);
    if (read(p2[0], buf, sizeof(buf))) {
      printf("%d: received ", getpid());
      write(1, buf, sizeof(buf));
    } else {
      printf("%d:pipe read failed!\n", getpid());
    }
    wait(0);
  } else {
    printf("fork error\n");
    exit(1);
  }
  exit(0);
}