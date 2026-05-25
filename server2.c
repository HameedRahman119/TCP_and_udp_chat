#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int sfd,cfd;
    char sendbuf[1024],recvbuf[1024];
    struct sockaddr_in server,client;
    socklen_t len;

    sfd=socket(AF_INET,SOCK_STREAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(5001);
    server.sin_addr.s_addr=INADDR_ANY;

    bind(sfd,(struct sockaddr*)&server,sizeof(server));

    listen(sfd,5);

    len=sizeof(client);

    cfd=accept(sfd,(struct sockaddr*)&client,&len);

    while(1)
    {
        recv(cfd,recvbuf,sizeof(recvbuf),0);

        printf("[Client]: %s",recvbuf);

        if(strncmp(recvbuf,"exit",4)==0)
            break;

        printf("[Server]: ");
        fgets(sendbuf,sizeof(sendbuf),stdin);

        send(cfd,sendbuf,sizeof(sendbuf),0);

        if(strncmp(sendbuf,"exit",4)==0)
            break;
    }

    close(cfd);
    close(sfd);

    return 0;
}
