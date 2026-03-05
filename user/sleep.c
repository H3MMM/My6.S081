#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int 
main(int argc, char *argv[]) 
{
    int ticks;  
    if (argc < 1) {
      printf("sleep: You must pass an argument\n");
      exit(1);
    }
    ticks = atoi(argv[1]); //输入的是字符串，要转成整数
    sleep(ticks);

  
  exit(0);
}