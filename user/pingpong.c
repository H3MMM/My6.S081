#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define bufSize (5)

int main(int argc, char *argv[]) {
  // pipe是半双工，就像单向道，所以必须开两个管道
  int child[2], parent[2]; // child是子进程的读写，parent是父进程的读写
  char buf[bufSize];

  pipe(child); 
  pipe(parent);
  int pid = fork();
  // pid为0就是子进程
  // 要用哪条管道，读/写，就关闭对应管道的对应口
  if (pid == 0) {
    // 我想读child，则关闭child写端
    close(child[1]);
    if (read(child[0], buf, sizeof(buf))) {
      printf("%d: received ", getpid());
      write(1, buf, sizeof(buf));
      close(child[0]);
    } else {
      printf("%d: pipe read failed!\n", getpid());
    }

    close(parent[0]);
    write(parent[1], "pong\n", bufSize);
    close(parent[1]);  //用完记得关
    exit(0);
  } else if (pid > 0) {
    close(child[0]);
    write(child[1], "ping\n", bufSize);
    close(child[1]);
    close(parent[1]);
    if (read(parent[0], buf, sizeof(buf))) {
      printf("%d: received ", getpid());
      write(1, buf, sizeof(buf));
      close(parent[0]);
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