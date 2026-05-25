#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server_fd, client_socket;
    struct sockaddr_in server_addr;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    listen(server_fd, 1);

    printf("Waiting for client...\n");

    client_socket = accept(server_fd, NULL, NULL);

    printf("Client connected!\n");

    while (1)
    {
        memset(buffer, 0, sizeof(buffer));

        recv(client_socket, buffer, sizeof(buffer), 0);

        printf("[Client]: %s", buffer);

        if (strncmp(buffer, "exit", 4) == 0)
            break;

        printf("[Server]: ");
        fgets(buffer, sizeof(buffer), stdin);

        send(client_socket, buffer, strlen(buffer), 0);

        if (strncmp(buffer, "exit", 4) == 0)
            break;
    }

    close(client_socket);
    close(server_fd);

    return 0;
}
