
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

int buffer[5];
int in = 0, out = 0;

sem_t empty, full;
pthread_mutex_t mutex;

void *producer(void *arg)
{
    int i;

    for(i = 1; i <= 5; i++)
    {
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        buffer[in] = i;
        printf("Produced: %d\n", i);

        in = (in + 1) % 5;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
    }

    return NULL;
}

void *consumer(void *arg)
{
    int i, item;

    for(i = 1; i <= 5; i++)
    {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        item = buffer[out];
        printf("Consumed: %d\n", item);

        out = (out + 1) % 5;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
    }

    return NULL;
}

int main()
{
    pthread_t p, c;

    sem_init(&empty, 0, 5);
    sem_init(&full, 0, 0);

    pthread_mutex_init(&mutex, NULL);

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}

/*
========== PRACTICAL DETAILS ==========

Buffer Size: 5
Producer Items: 5
Consumer Items: 5

Initial Values:
empty = 5
full  = 0

Expected Output (order may vary):

Produced: 1
Consumed: 1
Produced: 2
Consumed: 2
Produced: 3
Consumed: 3
Produced: 4
Consumed: 4
Produced: 5
Consumed: 5

========================================
*/

/*
1. Use the following commands to check the files and compiler:
   ls
   gcc --version

6. If GCC is not installed, execute:
   sudo apt update
   sudo apt install build-essential
*/

/*
Practical 8 - Producer Consumer Problem
Steps to Execute:

gcc Chit08_ProducerConsumer_5_Items.c -o p8 -pthread
./p8

1. Compile the program using GCC with the pthread library.
2. Execute the program.
3. Observe the producer inserting items into the buffer.
4. Observe the consumer removing items from the buffer.
5. Verify synchronization between producer and consumer.
*/
