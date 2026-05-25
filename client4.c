#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int cfd,n;
    char buf[1024];
    FILE *fp;
    struct sockaddr_in server;

    cfd=socket(AF_INET,SOCK_STREAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(5003);
    server.sin_addr.s_addr=inet_addr("127.0.0.1");

    connect(cfd,(struct sockaddr*)&server,sizeof(server));

    fp=fopen("input.txt","r");

    while((n=fread(buf,1,sizeof(buf),fp))>0)
    {
        send(cfd,buf,n,0);
    }

    fclose(fp);

    close(cfd);

    return 0;
}
