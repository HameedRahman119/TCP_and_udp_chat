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
    server.sin_port=htons(5004);
    server.sin_addr.s_addr=inet_addr("127.0.0.1");

    connect(cfd,(struct sockaddr*)&server,sizeof(server));

    printf("Enter Name and Roll Number: ");
    fgets(buf,sizeof(buf),stdin);

    send(cfd,buf,sizeof(buf),0);

    close(cfd);

    return 0;
}
