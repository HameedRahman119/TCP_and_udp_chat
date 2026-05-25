#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<ctype.h>
#include<arpa/inet.h>

int main()
{
    int sfd,n,i;
    char buf[1024];
    struct sockaddr_in server,client;
    socklen_t len;

    sfd=socket(AF_INET,SOCK_DGRAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(5002);
    server.sin_addr.s_addr=INADDR_ANY;

    bind(sfd,(struct sockaddr*)&server,sizeof(server));

    len=sizeof(client);

    n=recvfrom(sfd,buf,sizeof(buf),0,(struct sockaddr*)&client,&len);

    buf[n]='\0';

    for(i=0;buf[i]!='\0';i++)
        buf[i]=toupper(buf[i]);

    sendto(sfd,buf,strlen(buf),0,(struct sockaddr*)&client,len);

    close(sfd);

    return 0;
}
