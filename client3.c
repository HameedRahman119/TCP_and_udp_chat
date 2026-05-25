#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int cfd,n;
    char buf[1024]="Networking Lab";
    struct sockaddr_in server;
    socklen_t len;

    cfd=socket(AF_INET,SOCK_DGRAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(5002);
    server.sin_addr.s_addr=inet_addr("127.0.0.1");

    sendto(cfd,buf,strlen(buf),0,(struct sockaddr*)&server,sizeof(server));

    printf("Sent: %s\n",buf);

    len=sizeof(server);

    n=recvfrom(cfd,buf,sizeof(buf),0,(struct sockaddr*)&server,&len);

    buf[n]='\0';

    printf("Received: %s\n",buf);

    close(cfd);

    return 0;
}
