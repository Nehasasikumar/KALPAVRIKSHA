#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
typedef struct {
    int *buffer;
    int capacity;
    int front;
    int rear;
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
    int totalConsumed;
    long long sum;
    int finishedProducers;
    int totalProducers;
} Buffer;

typedef struct {
    int *values;
    int start;
    int end;
    Buffer *shared;
} ProducerArgs;
Buffer sharedBuffer;

void initializeBuffer(int capacity, int producers) {
    sharedBuffer.buffer = malloc(capacity * sizeof(int));
    sharedBuffer.capacity = capacity;
    sharedBuffer.front = 0;
    sharedBuffer.rear = -1;
    sharedBuffer.count = 0;
    sharedBuffer.totalConsumed = 0;
    sharedBuffer.sum = 0;
    sharedBuffer.finishedProducers = 0;
    sharedBuffer.totalProducers = producers;
    pthread_mutex_init(&sharedBuffer.mutex, NULL);
    pthread_cond_init(&sharedBuffer.not_full, NULL);
    pthread_cond_init(&sharedBuffer.not_empty, NULL);
}

void insert(int value) {
    pthread_mutex_lock(&sharedBuffer.mutex);
    while (sharedBuffer.count == sharedBuffer.capacity) {
        pthread_cond_wait(&sharedBuffer.not_full, &sharedBuffer.mutex);
    }
    sharedBuffer.rear = (sharedBuffer.rear + 1) % sharedBuffer.capacity;
    sharedBuffer.buffer[sharedBuffer.rear] = value;
    sharedBuffer.count++;
    pthread_cond_signal(&sharedBuffer.not_empty);
    pthread_mutex_unlock(&sharedBuffer.mutex);
}

int removeElement() {
    pthread_mutex_lock(&sharedBuffer.mutex);
    while (sharedBuffer.count == 0 && sharedBuffer.finishedProducers < sharedBuffer.totalProducers) {
        pthread_cond_wait(&sharedBuffer.not_empty, &sharedBuffer.mutex);
    }
    if (sharedBuffer.count == 0 && sharedBuffer.finishedProducers == sharedBuffer.totalProducers) {
        pthread_mutex_unlock(&sharedBuffer.mutex);
        return -1;
    }
    int value = sharedBuffer.buffer[sharedBuffer.front];
    sharedBuffer.front = (sharedBuffer.front + 1) % sharedBuffer.capacity;
    sharedBuffer.count--;
    pthread_cond_signal(&sharedBuffer.not_full);
    pthread_mutex_unlock(&sharedBuffer.mutex);
    return value;
}

void *produce(void *arg) {
    ProducerArgs *data = (ProducerArgs *)arg;
    for (int i = data->start; i < data->end; i++) {
        insert(data->values[i]);
    }
    pthread_mutex_lock(&sharedBuffer.mutex);
    sharedBuffer.finishedProducers++;
    pthread_cond_broadcast(&sharedBuffer.not_empty);
    pthread_mutex_unlock(&sharedBuffer.mutex);
    return NULL;
}

void *consume(void *arg) {
    while (1) {
        int value = removeElement();
        if (value == -1) {
            break;
        }
        pthread_mutex_lock(&sharedBuffer.mutex);
        sharedBuffer.totalConsumed++;
        sharedBuffer.sum += value;
        pthread_mutex_unlock(&sharedBuffer.mutex);
    }
    return NULL;
}

void destroyBuffer() {
    free(sharedBuffer.buffer);
    pthread_mutex_destroy(&sharedBuffer.mutex);
    pthread_cond_destroy(&sharedBuffer.not_full);
    pthread_cond_destroy(&sharedBuffer.not_empty);
}

int main() {
    int N, P, C, S;
    scanf("%d %d %d %d", &N, &P, &C, &S);
    int *values = malloc(N * sizeof(int));
    for (int i = 0; i < N; i++) {
        scanf("%d", &values[i]);
    }
    initializeBuffer(S, P);
    pthread_t producers[P];
    pthread_t consumers[C];
    ProducerArgs producerArgs[P];
    int portion = N / P;
    int remainder = N % P;
    int start = 0;
    for (int i = 0; i < P; i++) {
        int assigned = portion;
        if (i < remainder) {
            assigned++;
        }
        producerArgs[i].values = values;
        producerArgs[i].start = start;
        producerArgs[i].end = start + assigned;
        producerArgs[i].shared = &sharedBuffer;
        start += assigned;
    }
    for (int i = 0; i < C; i++) {
        pthread_create(&consumers[i], NULL, consume, NULL);
    }
    for (int i = 0; i < P; i++) {
        pthread_create(&producers[i], NULL, produce, &producerArgs[i]);
    }
    for (int i = 0; i < P; i++) {
        pthread_join(producers[i], NULL);
    }
    for (int i = 0; i < C; i++) {
        pthread_join(consumers[i], NULL);
    }
    printf("Total elements consumed: %d\n", sharedBuffer.totalConsumed);
    printf("Sum of elements: %lld\n", sharedBuffer.sum);
    destroyBuffer();
    free(values);
    return 0;
}
