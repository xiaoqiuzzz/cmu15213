/*
 * echo - read and echo text lines until client closes connection
 */
/* $begin echo */
#include "csapp.h"

void echo(int connfd) 
{
    size_t n; 
    char buf[MAXLINE]; 
    rio_t rio;

    Rio_readinitb(&rio, connfd);
    while((n = Rio_readlineb(&rio, buf, MAXLINE)) != 0) { //line:netp:echo:eof 
        // 读用户发送的内容 从 rio，为什么？
        printf("server received %d bytes\n", (int)n);
        Rio_writen(connfd, buf, n); // 写入connfd，经网络传给用户
    }
}
/* $end echo */

