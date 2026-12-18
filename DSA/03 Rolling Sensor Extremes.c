#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *arr;
    int front;
    int rear;
    int size;
    int capacity;
} Deque;

void initDeque(Deque *dq, int capacity) {
    dq->arr = malloc(capacity * sizeof(int));
    dq->front = 0;
    dq->rear = -1;
    dq->size = 0;
    dq->capacity = capacity;
}

int isEmpty(Deque *dq) {
    return dq->size == 0;
}

void pushBack(Deque *dq, int value) {
    if (dq->size == 0) {
        dq->front = 0;
        dq->rear = 0;
    }
    else {
        dq->rear = (dq->rear + 1) % dq->capacity;
    }
    dq->arr[dq->rear] = value;
    dq->size++;
}

void pushFront(Deque *dq, int value) {
    if (dq->size == 0) {
        dq->front = 0;
        dq->rear = 0;
    }
    else {
        dq->front = (dq->front - 1 + dq->capacity) % dq->capacity;
    }
    dq->arr[dq->front] = value;
    dq->size++;
}

void popFront(Deque *dq) {
    if (isEmpty(dq)) return;
    if (dq->size == 1) {
        dq->front = 0;
        dq->rear = -1;
    }
    else {
        dq->front = (dq->front + 1) % dq->capacity;
    }
    dq->size--;
}

void popBack(Deque *dq) {
    if (isEmpty(dq)) return;
    if (dq->size == 1) {
        dq->front = 0;
        dq->rear = -1;
    }
    else {
        dq->rear = (dq->rear - 1 + dq->capacity) % dq->capacity;
    }
    dq->size--;
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    int *arr = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    Deque minQ, maxQ;
    initDeque(&minQ, k);
    initDeque(&maxQ, k);
    for (int i = 0; i < n; i++) {
        int start = i - k + 1;
        while (!isEmpty(&minQ) && minQ.arr[minQ.front] < start) {
            popFront(&minQ);
        }
        while (!isEmpty(&maxQ) && maxQ.arr[maxQ.front] < start) {
            popFront(&maxQ);
        }
        while (!isEmpty(&minQ) && arr[minQ.arr[minQ.rear]] > arr[i]) {
            popBack(&minQ);
        }
        pushBack(&minQ, i);
        while (!isEmpty(&maxQ) && arr[maxQ.arr[maxQ.rear]] < arr[i]) {
            popBack(&maxQ);
        }
        pushBack(&maxQ, i);
        if (i >= k - 1) {
            int minIndex = minQ.arr[minQ.front];
            int maxIndex = maxQ.arr[maxQ.front];
            int difference = arr[maxIndex] - arr[minIndex];
            printf("%d %d %d %d %d\n", arr[minIndex], minIndex,arr[maxIndex], maxIndex,difference);
        }
    }
    free(arr);
    free(minQ.arr);
    free(maxQ.arr);
    return 0;
}
