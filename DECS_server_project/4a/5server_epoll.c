#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <sys/epoll.h>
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
    struct epoll_event ev;
    int max_fds;
    int epfd;
    struct epoll_event * event;
    int event_size = BUFFER_SIZE;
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

    if(listen(server_fd,5) < 0) {
        perror("Listen failed\n");
        close(server_fd);
        return val;
    }

    int status = fcntl(server_fd, F_SETFL, fcntl(server_fd, F_GETFL, 0) | O_NONBLOCK);
    if(status < 0){
        perror("calling fcntl,Socket fd error.\n");
        return val;
    }

    epfd = epoll_create(5);
    if(epfd < 0){
        perror("Epoll error\n");
        close(server_fd);
        return val;
    }

    event = (struct epoll_event *)malloc(50000*sizeof(struct epoll_event));
    ev.events = EPOLLIN;
    ev.data.fd = server_fd;
    if (epoll_ctl(epfd, EPOLL_CTL_ADD, server_fd, &ev) == -1) {
        perror("epoll_ctl ADD error");
        close(server_fd);
        return val;
    }

    while(1){
        int nfds = epoll_wait(epfd,event,event_size,0);
        if (nfds == -1) {
            perror("epoll_wait error");
            break;
        }
        for(int i = 0;i < nfds;i++){
            if (event[i].data.fd == server_fd) {
                if((client_fd = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) != -1) {
                    ev.events = EPOLLIN;
                    ev.data.fd = client_fd;
                    if (epoll_ctl(epfd, EPOLL_CTL_ADD, client_fd, &ev) == -1) {
                        perror("epoll_ctl ADD error");
                        close(client_fd);
                    }
                }
                else{
                    if (errno == ECONNREFUSED || errno == 111) {
                        printf("%ld\n",num);
                        printf("Connection refused: too many clients\n");
                        return val;
                    }
                }
            } 
            else {
                if (event[i].events == EPOLLIN) {
                    if (do_work(event[i].data.fd) == 0) {
                        close(event[i].data.fd);
                    }
                }
            }
        }
    }
    close(epfd);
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