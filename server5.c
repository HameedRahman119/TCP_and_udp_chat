#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<pthread.h>

void *client_handler(void *arg)
{
    int cfd=*(int*)arg;
    char buf[1024];

    recv(cfd,buf,sizeof(buf),0);

    printf("%s\n",buf);

    close(cfd);

    free(arg);

    return NULL;
}

int main()
{
    int sfd,*cfd;
    pthread_t t;
    struct sockaddr_in server,client;
    socklen_t len;

    sfd=socket(AF_INET,SOCK_STREAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(5004);
    server.sin_addr.s_addr=INADDR_ANY;

    bind(sfd,(struct sockaddr*)&server,sizeof(server));

    listen(sfd,5);

    while(1)
    {
        cfd=malloc(sizeof(int));

        len=sizeof(client);

        *cfd=accept(sfd,(struct sockaddr*)&client,&len);

        pthread_create(&t,NULL,client_handler,cfd);

        pthread_detach(t);
    }

    close(sfd);

    return 0;
}
