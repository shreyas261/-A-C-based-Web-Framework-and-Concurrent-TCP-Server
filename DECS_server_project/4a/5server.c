#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024


int main(int argc, char *argv[]){
    int server_fd, client_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *hello = "hello";
    char *world = "world";
    int val = -1;
    long num = 0;

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Socket failed\n");
        return val;
    }
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt SO_REUSEADDR failed");
        close(server_fd);
        return val;
    }


    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if(bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed\n");
        close(server_fd);
        return val;
    }

    if(listen(server_fd,5) < 0) {
        perror("Listen failed\n");
        close(server_fd);
        return val;
    }

    while(1){
        if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("Accept failed\n");
            if (errno == ECONNREFUSED || errno == 111) {
                printf("%ld\n",num);
                printf("Connection refused: too many clients\n");
                return val;
            }
            return val;
        }
        num++;
        recv(client_fd, buffer, BUFFER_SIZE,0);
        printf("Message received: %s\n", buffer);
        if (strcmp(buffer, hello) == 0) {
            send(client_fd, world, strlen(world), 0);
        }
        close(client_fd);
        memset(buffer, 0, sizeof(buffer));
    }
    return 0;
}

