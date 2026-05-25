#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int sfd,cfd,n;
    char buf[1024];
    FILE *fp;
    struct sockaddr_in server,client;
    socklen_t len;

    sfd=socket(AF_INET,SOCK_STREAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(5003);
    server.sin_addr.s_addr=INADDR_ANY;

    bind(sfd,(struct sockaddr*)&server,sizeof(server));

    listen(sfd,5);

    len=sizeof(client);

    cfd=accept(sfd,(struct sockaddr*)&client,&len);

    fp=fopen("received.txt","w");

    while((n=recv(cfd,buf,sizeof(buf),0))>0)
    {
        fwrite(buf,1,n,fp);
    }

    fclose(fp);

    printf("File Transfer Successful\n");

    close(cfd);
    close(sfd);

    return 0;
}
