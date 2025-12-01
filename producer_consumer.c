// Producer-Consumer Problem using Threads and Semaphores (C Program)

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define SIZE 5      // buffer size
int buffer[SIZE];
int in = 0, out = 0;

sem_t empty;        // counts empty slots
sem_t full;         // counts filled slots
sem_t mutex;        // binary semaphore for mutual exclusion

void *producer(void *arg) {
    int i;
    for (i = 1; i <= 5; i++) {           // produce 5 items
        sem_wait(&empty);               // wait for empty slot
        sem_wait(&mutex);               // enter critical section

        buffer[in] = i;
        printf("Producer produced: %d\n", i);
        in = (in + 1) % SIZE;

        sem_post(&mutex);               // leave critical section
        sem_post(&full);                // increase count of full slots

        sleep(1);
    }
    return NULL;
}

void *consumer(void *arg) {
    int i, item;
    for (i = 1; i <= 5; i++) {          // consume 5 items
        sem_wait(&full);                // wait for available item
        sem_wait(&mutex);               // enter critical section

        item = buffer[out];
        printf("Consumer consumed: %d\n", item);
        out = (out + 1) % SIZE;

        sem_post(&mutex);               // leave critical section
        sem_post(&empty);               // increase count of empty slots

        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t prod, cons;

    sem_init(&empty, 0, SIZE);          // all slots empty at start
    sem_init(&full, 0, 0);              // no item at start
    sem_init(&mutex, 0, 1);             // mutex = 1

    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);

    return 0;
}


cd "/mnt/c/Users/vaibhav/Desktop/os programs"
gcc producer_consumer.c -o pc -lpthread
./pc