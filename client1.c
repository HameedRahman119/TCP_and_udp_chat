#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int cfd;
    char buf[1024];
    struct sockaddr_in server;

    cfd=socket(AF_INET,SOCK_STREAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(5000);
    server.sin_addr.s_addr=inet_addr("127.0.0.1");

    connect(cfd,(struct sockaddr*)&server,sizeof(server));

    send(cfd,"Hello Server",13,0);

    recv(cfd,buf,sizeof(buf),0);

    printf("Server Reply: %s\n",buf);

    close(cfd);

    return 0;
}
