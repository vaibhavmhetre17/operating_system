// Reader-Writer Problem using Threads and Mutex (C Program)

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int readcount = 0;          // number of readers currently reading
int data = 0;               // shared data (critical resource)

pthread_mutex_t mutex;      // mutex for updating readcount
pthread_mutex_t wrt;        // mutex for writers (and first/last reader)

void *reader(void *arg) {
    int id = (int)(long)arg;

    // Entry section for reader
    pthread_mutex_lock(&mutex);
    readcount++;
    if (readcount == 1) {   // first reader locks wrt
        pthread_mutex_lock(&wrt);
    }
    pthread_mutex_unlock(&mutex);

    // Critical section (reading)
    printf("Reader %d: reading data = %d\n", id, data);
    sleep(1);

    // Exit section for reader
    pthread_mutex_lock(&mutex);
    readcount--;
    if (readcount == 0) {   // last reader unlocks wrt
        pthread_mutex_unlock(&wrt);
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void *writer(void *arg) {
    int id = (int)(long)arg;

    // Entry section for writer
    pthread_mutex_lock(&wrt);

    // Critical section (writing)
    data++;
    printf("Writer %d: writing data = %d\n", id, data);
    sleep(1);

    // Exit section for writer
    pthread_mutex_unlock(&wrt);

    return NULL;
}

int main() {
    int i;
    pthread_t rtid[5], wtid[5];

    pthread_mutex_init(&mutex, NULL);
    pthread_mutex_init(&wrt, NULL);

    // create reader threads
    for (i = 0; i < 5; i++) {
        pthread_create(&rtid[i], NULL, reader, (void *)(long)(i + 1));
    }

    // create writer threads
    for (i = 0; i < 5; i++) {
        pthread_create(&wtid[i], NULL, writer, (void *)(long)(i + 1));
    }

    // join reader threads
    for (i = 0; i < 5; i++) {
        pthread_join(rtid[i], NULL);
    }

    // join writer threads
    for (i = 0; i < 5; i++) {
        pthread_join(wtid[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    pthread_mutex_destroy(&wrt);

    return 0;
}



gcc reader_writer.c -o rw -lpthread
./rw
