#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <assert.h>


int account_balance = 0;
pthread_mutex_t lock;

void *increment(void * deposit)
{
    int * dep = (int *)deposit;
    pthread_mutex_lock(&lock);
    for (int i = 0; i < *dep; i++)
    {
        for(int j = 0;j < 1e6;j++)
            account_balance++;
    }
    pthread_mutex_unlock(&lock);
}


double GetTime() {
    struct timeval t;
    int rc = gettimeofday(&t, NULL);
    assert(rc == 0);
    return (double) t.tv_sec + (double) t.tv_usec/1e6;
}

int main(int argc, char *argv[])
{
    double start = GetTime();
    if(argc < 2){
        printf("Pass number of threads as args.\n");
        exit(0);
    }
    
    int threadNum = atoi(argv[1]);
    int deposit = 2048/threadNum;
    pthread_t th[threadNum];
    int i;
    for (i = 0; i < threadNum; i++)
    {
        if (pthread_create(th + i, NULL, &increment, &deposit) != 0)
        {
            perror("Failed to create thread");
            return 1;
        }
        printf("Transaction %d has started\n", i);
    }
    for (i = 0; i < threadNum; i++)
    {
        if (pthread_join(th[i], NULL) != 0)
        {
            return 2;
        }
        printf("Transaction %d has finished\n", i);
    }
    printf("Account Balance is : %d\n", account_balance);
    double end = GetTime();
    printf("Time spent: %lf ms\n",end - start);
    return 0;
}