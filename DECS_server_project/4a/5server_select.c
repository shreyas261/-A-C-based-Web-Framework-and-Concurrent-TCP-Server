#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <sys/select.h>
#include <sys/time.h>
#include <errno.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 1024


int do_work(int );

int main(int argc, char *argv[]){
    int server_fd, client_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *hello = "hello";
    char *world = "world";
    int val = -1;
    struct ifreq ifr;
    fd_set rfds,pfds;
    struct  timeval * t = (struct timeval *)malloc(sizeof(struct timeval));
    t -> tv_sec = 0;
    t -> tv_usec = 0;
    long num = 0;

    if ((server_fd = socket(AF_INET, SOCK_STREAM,0)) == 0) {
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

    if(listen(server_fd, 5) < 0) {
        perror("Listen failed\n");
        close(server_fd);
        return val;
    }

    int status = fcntl(server_fd, F_SETFL, fcntl(server_fd, F_GETFL, 0) | O_NONBLOCK);
    if(status < 0){
        perror("calling fcntl,Socket fd error.\n");
        return val;
    }

    FD_ZERO(&pfds);
    while(1){
        FD_ZERO(&rfds);
        FD_SET(server_fd, &rfds);
        
        if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            if(errno != EAGAIN){
                perror("Accept failed");
                return val;
            }
            if (errno == ECONNREFUSED || errno  == 111) {
                printf("%ld\n",num);
                printf("Connection refused: too many clients\n");
                return val;
            }
        } 
        else {
            num++;
            FD_SET(client_fd,&pfds);
        }
        
        rfds = pfds;
        int on_serv = select(1024,&rfds,NULL,NULL,t);

        if(on_serv > 0){
            for(int fd = 0;fd < 1024;fd++){
                if(FD_ISSET(fd,&rfds) && fd != server_fd){
                    do_work(fd);
                    close(fd);
                    FD_CLR(fd,&pfds);
                }
            }
        }

    }
    close(server_fd);
    return 0;
}

int do_work(int client_fd){
    char buffer[BUFFER_SIZE] = {0};
    char *hello = "hello";
    char *world = "world";
    int num = recv(client_fd, buffer, BUFFER_SIZE,0);
    if(num < 0){
        printf("Client Data Error\n");
        return -1;
    }
    printf("Message Recieved : %s\n",buffer);
    if (strcmp(buffer, hello) == 0) {
        send(client_fd, world, strlen(world), 0);
    }
    else{
        printf("Invalid Message Recieved.\n");
        return(-1);
    }
    return 0;
}