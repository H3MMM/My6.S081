#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"


void 
find(char* path, char* fileToFind) {
    char buf[512], *pathName;
    int fd;
    struct dirent de; // 目录项结构体，包含文件名和 inode 编号
    struct stat st;   // 文件状态结构体，包含类型、大小、inode 号等

    // 以只读模式（0，即 O_RDONLY）打开路径
    if((fd = open(path, 0)) < 0){
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }

    // 获取该文件/目录的状态信息存入 st
    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        return;
    }
    // 根据文件类型进行不同的处理
    switch(st.type){
    case T_FILE:
        // 如果是普通文件，不需要处理
        break;

    case T_DIR:
        // 如果是目录，检查路径长度是否溢出缓冲区
        if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
            printf("find: path too long\n");
            break;
        }
        // 准备拼接子文件的路径：先拷贝当前目录路径到 buf
        strcpy(buf, path);
        pathName = buf+strlen(buf);
        *pathName++ = '/'; // 在路径末尾添加斜杠

        // 循环读取目录文件中的每一个目录项 (dirent)
        // 目录在 Unix 中就像一个特殊的文件，其内容是一系列的 dirent 结构
        while(read(fd, &de, sizeof(de)) == sizeof(de)){
            // inum 为 0 表示该目录项为空（可能文件已被删除）
            if(de.inum == 0)
                continue;
            // 将目录项中的文件名拼接到之前的路径后面
            memmove(pathName, de.name, DIRSIZ);
            pathName[DIRSIZ] = 0; // 确保字符串以 null 结尾
                
            //这里有点关键,需要检查pathName是不是"."或者"..",这两个套在一起会无限循环
            if(strcmp(pathName, ".") == 0 || strcmp(pathName, "..") == 0) {
                continue; //应该是continue,否则找到一个. || ..后面的目录就不会去查了
            }
    
            // 获取该子文件的状态信息
            if(stat(buf, &st) < 0){
                printf("find: cannot stat %s\n", buf);
                continue;
            }
            //find操作
            if(strcmp(pathName, fileToFind) == 0) {
                printf("%s\n", buf);
            }
            if(st.type == T_DIR)
            find(buf, fileToFind);
        }
        break;
    }
    close(fd); // 操作完成后关闭文件描述符
    
}


int main(int argc, char* argv[]) {
   if(argc < 3) {
    printf("What do you want to find?\n");
    exit(1);
   }
   find(argv[1],argv[2]);
   exit(0);
}