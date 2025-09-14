/*
 * echoclient.c - An echo client
 */
/* $begin echoclientmain */
#include "csapp.h"

int main(int argc, char **argv) 
{
    int clientfd;
    char *host, *port, buf[MAXLINE];
    rio_t rio;

    if (argc != 3) {
	fprintf(stderr, "usage: %s <host> <port>\n", argv[0]);
	exit(0);
    }
    host = argv[1];
    port = argv[2];

    clientfd = Open_clientfd(host, port);
    Rio_readinitb(&rio, clientfd); // 绑定rio到clientfd

    while (Fgets(buf, MAXLINE, stdin) != NULL) {
        Rio_writen(clientfd, buf, strlen(buf)); // 写用户输入的内容 入 clientfd，经网络传给服务器
        Rio_readlineb(&rio, buf, MAXLINE); // 读server返回的内容 从 rio？为什么？
                                           // 实际上还是从clientfd读的。这样做是为了更新下一个待读取字符
                                           // 的位置吗？以便在未收到server时阻塞？
        Fputs(buf, stdout);
    }
    Close(clientfd); //line:netp:echoclient:close
    exit(0);
}
/* $end echoclientmain */
