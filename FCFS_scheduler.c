#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define HASH_SIZE 100
#define MAX_KILLS 100

typedef struct PCB {
    int pid;
    char name[50];
    int burstTime;
    int ioStart;
    int ioDuration;
    int executed;
    int ioRemaining;
    int ioUsed;
    int waitingTime;
    int completionTime;
    int ioStarted;
    int terminated;
    int killed;
    struct PCB *hashNext;
    struct PCB *queueNext;
} PCB;

typedef struct Queue {
    PCB *front;
    PCB *rear;
} Queue;

typedef struct KillEvent {
    int pid;
    int time;
} KillEvent;

PCB *hashTable[HASH_SIZE];
Queue readyQueue, waitingQueue, terminatedQueue;
KillEvent kills[MAX_KILLS];
int killCount = 0;
int currentTime = 0;

int hashFunction(int pid) {
    return pid % HASH_SIZE;
}

void initializeQueue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

void insertHash(PCB *p) {
    int index = hashFunction(p->pid);
    p->hashNext = hashTable[index];
    hashTable[index] = p;
}

PCB *searchHash(int pid) {
    int index = hashFunction(pid);
    PCB *temp = hashTable[index];
    while (temp != NULL) {
        if (temp->pid == pid) {
            return temp;
        }
        temp = temp->hashNext;
    }
    return NULL;
}

void enqueue(Queue *q, PCB *p) {
    p->queueNext = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = p;
    }
    else {
        q->rear->queueNext = p;
        q->rear = p;
    }
}

PCB *dequeue(Queue *q) {
    if (q->front == NULL) {
        return NULL;
    }
    PCB *temp = q->front;
    q->front = q->front->queueNext;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    temp->queueNext = NULL;
    return temp;
}

void removeProcess(Queue *q, PCB *p) {
    PCB *temp = q->front;
    PCB *prev = NULL;
    while (temp != NULL) {
        if (temp == p) {
            if (prev == NULL) {
                q->front = temp->queueNext;
            }
            else {
                prev->queueNext = temp->queueNext;
            }
            if (q->rear == temp) {
                q->rear = prev;
            }
            temp->queueNext = NULL;
            return;
        }
        prev = temp;
        temp = temp->queueNext;
    }
}

void terminateProcess(PCB *p, int time, int isKilled) {
    if (p == NULL || p->terminated) {
        return;
    }
    removeProcess(&readyQueue, p);
    removeProcess(&waitingQueue, p);
    p->terminated = 1;
    p->killed = isKilled;
    p->completionTime = time;
    enqueue(&terminatedQueue, p);
}

void createProcess(char name[], int pid, int burst, int ioStart, int ioDuration) {
    PCB *p = (PCB *)malloc(sizeof(PCB));
    if (p == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    p->pid = pid;
    strcpy(p->name, name);
    p->burstTime = burst;
    p->ioStart = ioStart;
    p->ioDuration = ioDuration;
    p->executed = 0;
    p->ioRemaining = 0;
    p->ioUsed = 0;
    p->waitingTime = 0;
    p->completionTime = 0;
    p->ioStarted = 0;
    p->terminated = 0;
    p->killed = 0;
    p->hashNext = NULL;
    p->queueNext = NULL;
    insertHash(p);
    enqueue(&readyQueue, p);
}

void processKillEvents(int time, PCB **running) {
    for (int i = 0; i < killCount; i++) {
        if (kills[i].time == time) {
            PCB *p = searchHash(kills[i].pid);
            if (p != NULL && !p->terminated) {
                printf("\nTime %d: Process %s (PID %d) KILLED\n", time, p->name, p->pid);
                if (*running == p) {
                    *running = NULL;
                }
                terminateProcess(p, time, 1);
            }
        }
    }
}

void updateIO(PCB *newlyBlocked) {
    PCB *temp = waitingQueue.front;
    PCB *prev = NULL;
    while (temp != NULL) {
        PCB *next = temp->queueNext;
        if (temp == newlyBlocked) {
            prev = temp;
            temp = next;
            continue;
        }
        temp->ioRemaining--;
        if (temp->ioRemaining <= 0) {
            if (prev == NULL) {
                waitingQueue.front = next;
            }
            else {
                prev->queueNext = next;
            }
            if (waitingQueue.rear == temp) {
                waitingQueue.rear = prev;
            }
            temp->queueNext = NULL;
            printf("Time %d: IO completed for %s\n", currentTime + 1, temp->name);
            enqueue(&readyQueue, temp);
        }
        else {
            prev = temp;
        }
        temp = next;
    }
}

void updateWaitingTime() {
    PCB *temp = readyQueue.front;
    while (temp != NULL) {
        temp->waitingTime++;
        temp = temp->queueNext;
    }
}

void runScheduler() {
    PCB *running = NULL;
    while (readyQueue.front != NULL || waitingQueue.front != NULL || running != NULL) {
        processKillEvents(currentTime, &running);
        if (running == NULL) {
            running = dequeue(&readyQueue);
            if (running != NULL) {
                printf("\nTime %d: Running %s (PID %d)\n", currentTime, running->name, running->pid);
            }
        }
        updateWaitingTime();
        PCB *newlyBlocked = NULL;
        if (running != NULL) {
            running->executed++;
            printf("Time %d: %s executing (%d/%d)\n", currentTime, running->name, running->executed, running->burstTime);
            if (running->executed == running->burstTime) {
                printf("Time %d: Process %s COMPLETED\n", currentTime + 1, running->name);
                terminateProcess(running, currentTime + 1, 0);
                running = NULL;
            }
            else if (!running->ioStarted && running->ioDuration > 0 && running->executed == running->ioStart) {
                running->ioStarted = 1;
                running->ioRemaining = running->ioDuration;
                running->ioUsed = running->ioDuration;
                printf("Time %d: %s BLOCKED for IO\n", currentTime + 1, running->name);
                newlyBlocked = running;
                enqueue(&waitingQueue, running);
                running = NULL;
            }
        }
        updateIO(newlyBlocked);
        currentTime++;
        sleep(1);
    }
    processKillEvents(currentTime, &running);
}

void displayResults() {
    printf("\n========== FCFS SCHEDULING RESULTS ==========\n");
    printf("%-8s %-12s %-8s %-12s %-12s %-10s\n", "PID", "Name", "CPU", "IO", "Turnaround", "Waiting");
    PCB *temp = terminatedQueue.front;
    while (temp != NULL) {
        if (temp->killed) {
            printf("%-8d %-12s %-8d %-12d %-16s %-10s\n", temp->pid, temp->name, temp->executed, temp->ioUsed, "-", "-");
        }
        else {
            int turnaround = temp->completionTime;
            printf("%-8d %-12s %-8d %-12d %-16d %-10d\n", temp->pid, temp->name, temp->burstTime, temp->ioUsed, turnaround, temp->waitingTime);
        }
        temp = temp->queueNext;
    }
}

void freeMemory() {
    for (int i = 0; i < HASH_SIZE; i++) {
        PCB *temp = hashTable[i];
        while (temp != NULL) {
            PCB *next = temp->hashNext;
            free(temp);
            temp = next;
        }
        hashTable[i] = NULL;
    }
}

int main() {
    initializeQueue(&readyQueue);
    initializeQueue(&waitingQueue);
    initializeQueue(&terminatedQueue);
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("\nEnter process details:\n");
    printf("Name PID CPU_Burst IO_Start IO_Duration\n");
    for (int i = 0; i < n; i++) {
        char name[50];
        int pid, burst, ioStart, ioDuration;
        scanf("%49s %d %d %d %d", name, &pid, &burst, &ioStart, &ioDuration);
        createProcess(name, pid, burst, ioStart, ioDuration);
    }
    printf("\nEnter number of KILL events: ");
    scanf("%d", &killCount);
    if (killCount > MAX_KILLS) {
        printf("Too many kill events!\n");
        freeMemory();
        return 1;
    }
    printf("\nEnter KILL events (PID TIME):\n");
    for (int i = 0; i < killCount; i++) {
        scanf("%d %d", &kills[i].pid, &kills[i].time);
    }
    runScheduler();
    displayResults();
    freeMemory();
    return 0;
}