#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <limits.h>
#include <stdbool.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <assert.h>
#include <pthread.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

struct List {
    int fd;
    struct List* next;
};

struct List * createNode(int );
void enqueue(int );
int dequeue();
int size();
double GetTime();
int client_work(int );
void * do_work();

pthread_mutex_t lock, lock1,enqueue_lock;
pthread_cond_t cond;
struct List *front = NULL;
struct List *rear = NULL;

int main(int argc, char *argv[]){
    if (argc != 3) {
        printf("Usage: sum <PORT NUMBER> <num_threads>\n");
        exit(EXIT_FAILURE);
    }

    int PORT = atoi(argv[1]);
    int num_threads = atoi(argv[2]);
    pthread_t th[num_threads];

    int server_fd, client_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *hello = "hello";
    char *world = "world";
    int val = -1;
    pthread_mutex_init(&lock, NULL);
    pthread_mutex_init(&lock1, NULL);
    pthread_mutex_init(&enqueue_lock, NULL);
    pthread_cond_init(&cond, NULL);

    if ((server_fd = socket(AF_INET, SOCK_STREAM,0)) == 0) {
        printf("Socket failed\n");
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

    if(listen(server_fd, 4096) < 0) {
        perror("Listen failed\n");
        close(server_fd);
        return val;
    }
    int i = 0;
    while(num_threads--){
        if (pthread_create(th + i, NULL, &do_work, NULL) != 0) {
            perror("Failed to create thread");
            return 1;
        }
        i++;
    }

    while(1){
        if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("Accept failed\n");
            return val;
        }
        pthread_mutex_lock(&enqueue_lock);
        enqueue(client_fd);
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&enqueue_lock);
    }

    close(server_fd);
    return 0;
}

void * do_work(){
    while(1){
        pthread_mutex_lock(&lock1);
        if(size() <= 0){
            pthread_cond_wait(&cond, &lock);
        }
        int client_fd = dequeue();
        pthread_mutex_unlock(&lock1);
        client_work(client_fd);
    }
}



int client_work(int client_fd){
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


struct List * createNode(int fd) {
    struct List * Node = (struct List *)malloc(sizeof(struct List));
    Node->fd = fd;
    Node->next = NULL;
    return Node;
}

void enqueue(int fd) {
    struct List *Node = createNode(fd);
    if (rear == NULL) {
        front = rear = Node;
    } 
    else {
        rear->next = Node;
        rear = Node;
    }
}

int dequeue() {
    if (front == NULL) {
        return -1;
    }
    struct List *temp = front;
    int data = temp -> fd;
    front = front -> next;

    if (front == NULL) {
        rear = NULL; 
    }
    free(temp);
    return data;
}

int size() {
    int length = 0;
    struct List *Node = front;
    while (Node != NULL) {
        length++;
        Node = Node->next;
    }
    return length;
}