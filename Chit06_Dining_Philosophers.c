#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t forks[5];
sem_t room;

void *philosopher(void *arg)
{
    int id = *(int *)arg;
    int i;

    for(i = 1; i <= 3; i++)
    {
        printf("Philosopher %d is thinking\n", id);
        sleep(1);

        sem_wait(&room);

        sem_wait(&forks[id]);
        sem_wait(&forks[(id + 1) % 5]);

        printf("Philosopher %d is eating\n", id);
        sleep(1);

        sem_post(&forks[id]);
        sem_post(&forks[(id + 1) % 5]);

        sem_post(&room);

        printf("Philosopher %d finished eating\n", id);
    }

    return NULL;
}

int main()
{
    pthread_t t[5];
    int id[5];
    int i;

    sem_init(&room, 0, 4);

    for(i = 0; i < 5; i++)
    {
        sem_init(&forks[i], 0, 1);
    }

    for(i = 0; i < 5; i++)
    {
        id[i] = i;
        pthread_create(&t[i], NULL, philosopher, &id[i]);
    }

    for(i = 0; i < 5; i++)
    {
        pthread_join(t[i], NULL);
    }

    for(i = 0; i < 5; i++)
    {
        sem_destroy(&forks[i]);
    }

    sem_destroy(&room);

    return 0;
}

/*
1. Use the following commands to check the files and compiler:
   ls
   gcc --version

6. If GCC is not installed, execute:
   sudo apt update
   sudo apt install build-essential
*/

/*
Practical 6 - Dining Philosophers Problem
Steps to Execute:

gcc Chit06_Dining_Philosophers.c -o p6 -pthread
./p6

1. Compile the program using GCC with the pthread library.
2. Execute the program.
3. Observe philosophers thinking and eating.
4. Observe fork allocation and synchronization.
5. Verify that deadlock is avoided.
*/
