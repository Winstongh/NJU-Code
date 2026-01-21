#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    int rc = fork(); // 创建子进程
    if (rc < 0) { // 如果fork失败
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) { // 子进程
        close(STDOUT_FILENO); // 关闭标准输出
        open("./p4.output", O_CREAT|O_WRONLY|O_TRUNC, S_IRWXU); // 打开（或创建）文件并重定向输出

        // 准备执行 wc 命令
        char *myargs[3];
        myargs[0] = strdup("wc"); // 程序名称
        myargs[1] = strdup("p4.c"); // 参数：要统计的文件
        myargs[2] = NULL; // 代表参数数组的结束
        execvp(myargs[0], myargs); // 执行 wc
    } else { // 父进程
        int wc = wait(NULL); // 等待子进程结束
    }
    return 0;
}