#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int cfd;
    char sendbuf[1024],recvbuf[1024];
    struct sockaddr_in server;

    cfd=socket(AF_INET,SOCK_STREAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(5001);
    server.sin_addr.s_addr=inet_addr("127.0.0.1");

    connect(cfd,(struct sockaddr*)&server,sizeof(server));

    while(1)
    {
        printf("[Client]: ");
        fgets(sendbuf,sizeof(sendbuf),stdin);

        send(cfd,sendbuf,sizeof(sendbuf),0);

        if(strncmp(sendbuf,"exit",4)==0)
            break;

        recv(cfd,recvbuf,sizeof(recvbuf),0);

        printf("[Server]: %s",recvbuf);

        if(strncmp(recvbuf,"exit",4)==0)
            break;
    }

    close(cfd);

    return 0;
}
