#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <assert.h>
#include <pthread.h>
#include <sys/wait.h>

struct input {
    char type;
    long num;
};

struct List {
    struct input data;
    struct List* next;
};

struct List * createNode(char, long);
void enqueue(char, long);
struct input dequeue();
int size();
double GetTime();
void processtask(long);
void * do_work();

long sum = 0;
long odd = 0;
long even = 0;
long min = INT_MAX;
long max = INT_MIN;
pthread_mutex_t lock, lock1;
struct List *front = NULL;
struct List *rear = NULL;
long num_task;

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: sum <infile> <num_threads>\n");
        exit(EXIT_FAILURE);
    }

    char *fn = argv[1];
    int num_threads = atoi(argv[2]);
    pthread_t th[num_threads];

    // Read from file
    FILE *fin = fopen(fn, "r");
    long t;
    fscanf(fin, "%ld\n", &t);
    printf("The number of tasks are: %ld\n", t);
    num_task = t;

    char type;
    long num;

    pthread_mutex_init(&lock, NULL);
    pthread_mutex_init(&lock1, NULL);

    double start = GetTime();

    // Create worker threads
    for (int i = 0; i < num_threads; i++) {
        if (pthread_create(th + i, NULL, &do_work, NULL) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Enqueue tasks from the input file
    while ((fscanf(fin, "%c %ld\n", &type, &num) == 2)) {
        pthread_mutex_lock(&lock);
        enqueue(type, num);
        pthread_mutex_unlock(&lock);
    }
    fclose(fin);

    // Wait till all tasks are complete
    for (int i = 0; i < num_threads; i++) {
        if (pthread_join(th[i], NULL) != 0) {
            return 2;
        }
    }

    printf("%ld %ld %ld %ld %ld\n", sum, odd, even, min, max);
    double end = GetTime();
    printf("Time Spent: %lf ms\n", end - start);

    // Clean up mutexes
    pthread_mutex_destroy(&lock);
    pthread_mutex_destroy(&lock1);

    return EXIT_SUCCESS;
}

void * do_work() {
    while (1) {
        pthread_mutex_lock(&lock);

        if (num_task <= 0) {
            pthread_mutex_unlock(&lock);
            break;
        }

        if (size() != 0) {
            num_task--;
            struct input data = dequeue();
            pthread_mutex_unlock(&lock);

            if (data.type == 'e') {
                continue;
            }

            if (data.type == 'p') { 
                // Process task
                processtask(data.num);
                printf("Task completed\n");
            } else if (data.type == 'w') { 
                // Wait for the specified duration
                sleep(data.num);
                printf("Wait Over\n");
            } else {
                printf("ERROR: Unrecognizable type '%c'\n", data.type);
                exit(EXIT_FAILURE);
            }
        } else {
            pthread_mutex_unlock(&lock); 
        }
    }

    return NULL;
}

struct List * createNode(char type, long num) {
    struct List * Node = (struct List *)malloc(sizeof(struct List));
    Node->data.type = type;
    Node->data.num = num;
    Node->next = NULL;
    return Node;
}

void enqueue(char type, long num) {
    struct List *Node = createNode(type, num);
    if (rear == NULL) {
        front = rear = Node;
    } else {
        rear->next = Node;
        rear = Node;
    }
}

struct input dequeue() {
    if (front == NULL) {
        struct input data;
        data.type = 'e';  // Return empty data if the queue is empty
        return data;
    }

    struct input data = front->data;
    struct List *temp = front;
    front = front->next;

    if (front == NULL) {
        rear = NULL;  // If the queue becomes empty, set rear to NULL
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

double GetTime() {
    struct timeval t;
    int rc = gettimeofday(&t, NULL);
    assert(rc == 0);
    return (double)t.tv_sec + (double)t.tv_usec / 1e6;
}

void processtask(long number) {
    // Simulate the task (sleep is NOT protected by a lock)
    sleep(number);

    // Lock only to update shared variables
    pthread_mutex_lock(&lock1);
    sum += number;

    if (number % 2 == 1) {
        odd++;
    } else {
        even++;
    }

    if (number < min) {
        min = number;
    }

    if (number > max) {
        max = number;
    }
    pthread_mutex_unlock(&lock1);
}
