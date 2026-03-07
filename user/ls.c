#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

// 格式化文件名：将路径转化为固定长度的字符串（右侧填充空格），方便对齐打印
char*
fmtname(char *path)
{
  static char buf[DIRSIZ+1];
  char *p;

  // 从后往前找，定位到最后一个斜杠 '/' 之后的第一个字符，即文件名
  for(p=path+strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;

  // 如果文件名长度超过预设的 DIRSIZ，直接返回原名
  if(strlen(p) >= DIRSIZ)
    return p;
  // 将文件名拷贝到静态缓冲区 buf
  memmove(buf, p, strlen(p));
  // 在文件名后面填充空格，直到达到 DIRSIZ 长度，实现对齐效果
  memset(buf+strlen(p), ' ', DIRSIZ-strlen(p));
  return buf;
}

void
ls(char *path)
{
  char buf[512], *p;
  int fd;
  struct dirent de; // 目录项结构体，包含文件名和 inode 编号
  struct stat st;   // 文件状态结构体，包含类型、大小、inode 号等

  // 以只读模式（0，即 O_RDONLY）打开路径
  if((fd = open(path, 0)) < 0){
    fprintf(2, "ls: cannot open %s\n", path);
    return;
  }

  // 获取该文件/目录的状态信息存入 st
  if(fstat(fd, &st) < 0){
    fprintf(2, "ls: cannot stat %s\n", path);
    close(fd);
    return;
  }

  // 根据文件类型进行不同的处理
  switch(st.type){
  case T_FILE:
    // 如果是普通文件，直接打印其格式化后的名字、类型、inode号和大小
    printf("%s %d %d %l\n", fmtname(path), st.type, st.ino, st.size);
    break;

  case T_DIR:
    // 如果是目录，检查路径长度是否溢出缓冲区
    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
      printf("ls: path too long\n");
      break;
    }
    
    // 准备拼接子文件的路径：先拷贝当前目录路径到 buf
    strcpy(buf, path);
    p = buf+strlen(buf);
    *p++ = '/'; // 在路径末尾添加斜杠

    // 循环读取目录文件中的每一个目录项 (dirent)
    // 目录在 Unix 中就像一个特殊的文件，其内容是一系列的 dirent 结构
    while(read(fd, &de, sizeof(de)) == sizeof(de)){
      // inum 为 0 表示该目录项为空（可能文件已被删除）
      if(de.inum == 0)
        continue;
      
      // 将目录项中的文件名拼接到之前的路径后面
      memmove(p, de.name, DIRSIZ);
      p[DIRSIZ] = 0; // 确保字符串以 null 结尾

      // 获取该子文件的状态信息
      if(stat(buf, &st) < 0){
        printf("ls: cannot stat %s\n", buf);
        continue;
      }
      // 打印子文件的信息
      printf("%s %d %d %d\n", fmtname(buf), st.type, st.ino, st.size);
    }
    break;
  }
  close(fd); // 操作完成后关闭文件描述符
}

int
main(int argc, char *argv[])
{
  int i;

  if(argc < 2){
    ls(".");
    exit(0);
  }
  for(i=1; i<argc; i++)
    ls(argv[i]);
  exit(0);
}
