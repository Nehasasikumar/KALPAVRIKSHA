#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

#define MAX 10

struct Ticket {
    char name[16];
    int seats;
    struct Ticket *next;
};

struct Queue {
    struct Ticket *front;
    struct Ticket *rear;
};

struct Booking {
    char name[16];
    int row;
    int startSeat;
    int endSeat;
    struct Booking *next;
};

int findBlock(char seats[MAX][MAX], int R, int C, int n, int *row, int *start) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j <= C - n; j++) {
            int found = 1;
            for (int k = j; k < j + n; k++) {
                if (seats[i][k] == '#') {
                    found = 0;
                    break;
                }
            }
            if (found) {
                *row = i;
                *start = j;
                return 1;
            }
        }
    }
    return 0;
}

int isValidName(char *name) {
    int len = strlen(name);
    if (len < 1 || len > 15) return 0;
    for (int i = 0; i < len; i++) {
        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
              (name[i] >= 'a' && name[i] <= 'z'))) {
            return 0;
        }
    }
    return 1;
}

int parseInt(char *str, int *value) {
    char *end;
    errno = 0;
    long num = strtol(str, &end, 10);
    if (str == end || *end != '\0' || errno == ERANGE ||
        num < INT_MIN || num > INT_MAX) {
        return 0;
    }
    *value = (int)num;
    return 1;
}

int isDuplicate(struct Booking *head, struct Queue *q, char *name) {
    struct Booking *b = head;
    while (b != NULL) {
        if (strcmp(b->name, name) == 0) return 1;
        b = b->next;
    }
    struct Ticket *t = q->front;
    while (t != NULL) {
        if (strcmp(t->name, name) == 0) return 1;
        t = t->next;
    }
    return 0;
}

void insertBooking(struct Booking **head, char *name, int row, int start, int n) {
    struct Booking *newNode = malloc(sizeof(struct Booking));
    if (newNode == NULL) return;
    strcpy(newNode->name, name);
    newNode->row = row;
    newNode->startSeat = start;
    newNode->endSeat = start + n - 1;
    newNode->next = *head;
    *head = newNode;
}

int bookSeats(char seats[MAX][MAX], int R, int C,struct Booking **bookings, char *name, int n) {
    int row, start;
    if (!findBlock(seats, R, C, n, &row, &start)) {
        return 0;
    }
    struct Booking *newNode = malloc(sizeof(struct Booking));
    if (newNode == NULL) return -1;
    strcpy(newNode->name, name);
    newNode->row = row;
    newNode->startSeat = start;
    newNode->endSeat = start + n - 1;
    newNode->next = *bookings;
    *bookings = newNode;
    for (int i = start; i < start + n; i++) {
        seats[row][i] = '#';
    }
    printf("Booked: %s %c%d", name, 'A' + row, start + 1);
    if (n > 1) {
        printf("-%c%d", 'A' + row, start + n);
    }
    printf("\n");
    return 1;
}

int enqueue(struct Queue *q, char *name, int n) {
    struct Ticket *newNode = malloc(sizeof(struct Ticket));
    if (newNode == NULL) return 0;
    strcpy(newNode->name, name);
    newNode->seats = n;
    newNode->next = NULL;
    if (q->front == NULL) {
        q->front = newNode;
        q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    return 1;
}

int serveWaitingList(char seats[MAX][MAX], int R, int C,struct Queue *q, struct Booking **bookings) {
    while (q->front != NULL) {
        int row, start;
        struct Ticket *temp = q->front;
        if (!findBlock(seats, R, C, temp->seats, &row, &start)) {
            break;
        }
        struct Booking *newNode = malloc(sizeof(struct Booking));
        if (newNode == NULL) return 0;
        strcpy(newNode->name, temp->name);
        newNode->row = row;
        newNode->startSeat = start;
        newNode->endSeat = start + temp->seats - 1;
        newNode->next = *bookings;
        *bookings = newNode;
        for (int i = start; i <= newNode->endSeat; i++) {
            seats[row][i] = '#';
        }
        q->front = temp->next;
        if (q->front == NULL) {
            q->rear = NULL;
        }
        printf("Booked from waitlist: %s %c%d",
               temp->name, 'A' + row, start + 1);
        if (temp->seats > 1) {
            printf("-%c%d", 'A' + row, newNode->endSeat + 1);
        }
        printf("\n");
        free(temp);
    }
    return 1;
}

void cancelBooking(char seats[MAX][MAX], struct Booking **bookings,char *name) {
    struct Booking *curr = *bookings;
    struct Booking *prev = NULL;
    while (curr != NULL) {
        if (strcmp(curr->name, name) == 0) {
            if (prev == NULL) {
                *bookings = curr->next;
            } else {
                prev->next = curr->next;
            }
            for (int i = curr->startSeat; i <= curr->endSeat; i++) {
                seats[curr->row][i] = '.';
            }
            free(curr);
            printf("Cancelled: %s\n", name);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

int removeWaitingCustomer(struct Queue *q, char *name) {
    struct Ticket *curr = q->front;
    struct Ticket *prev = NULL;
    while (curr != NULL) {
        if (strcmp(curr->name, name) == 0) {
            if (prev == NULL) {
                q->front = curr->next;
            } else {
                prev->next = curr->next;
            }
            if (curr == q->rear) {
                q->rear = prev;
            }
            free(curr);
            if (q->front == NULL) {
                q->rear = NULL;
            }
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0;
}

void displaySeats(char seats[MAX][MAX], int R, int C) {
    printf("Seat Map:\n");
    for (int i = 0; i < R; i++) {
        printf("%c ", 'A' + i);
        for (int j = 0; j < C; j++) {
            printf("%c", seats[i][j]);
        }
        printf("\n");
    }
}

void displayWaitingList(struct Queue *q) {
    printf("Waitlist:");
    if (q->front == NULL) {
        printf(" empty\n");
        return;
    }
    struct Ticket *temp = q->front;
    while (temp != NULL) {
        printf(" %s(%d)", temp->name, temp->seats);
        temp = temp->next;
    }
    printf("\n");
}

void freeMemory(struct Queue *q, struct Booking **bookings) {
    struct Ticket *temp;
    while (q->front != NULL) {
        temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    q->rear = NULL;
    struct Booking *b;
    while (*bookings != NULL) {
        b = *bookings;
        *bookings = (*bookings)->next;
        free(b);
    }
}

int tokenize(char *line, char *tokens[]) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (count == 4) return 4;
        tokens[count++] = token;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int readLine(char *line, int size) {
    if (fgets(line, size, stdin) == NULL) return 0;
    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return -1;
    }
    return 1;
}

int main() {
    int R, C;
    char line[256];
    char *tokens[4];
    struct Queue q = {NULL, NULL};
    struct Booking *bookings = NULL;
    int status = readLine(line, sizeof(line));
    if (status != 1) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    int count = tokenize(line, tokens);
    if (count != 2 ||
        !parseInt(tokens[0], &R) ||
        !parseInt(tokens[1], &C) ||
        R < 1 || R > 10 || C < 1 || C > 10) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    char seats[MAX][MAX];
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            seats[i][j] = '.';
        }
    }
    while ((status = readLine(line, sizeof(line))) != 0) {
        if (status == -1) {
            printf("Error: Invalid input.\n");
            continue;
        }
        count = tokenize(line, tokens);
        if (count == 1 && strcmp(tokens[0], "E") == 0) {
            break;
        }
        if (count == 1 && strcmp(tokens[0], "M") == 0) {
            displaySeats(seats, R, C);
            continue;
        }
        if (count == 1 && strcmp(tokens[0], "W") == 0) {
            displayWaitingList(&q);
            continue;
        }
        if (count == 3 && strcmp(tokens[0], "B") == 0) {
            int n;
            if (!isValidName(tokens[1]) ||
                !parseInt(tokens[2], &n) || n < 1 || n > C) {
                printf("Error: Invalid input.\n");
                continue;
            }
            if (isDuplicate(bookings, &q, tokens[1])) {
                printf("Error: Duplicate booking.\n");
                continue;
            }
            int result = bookSeats(seats, R, C, &bookings,tokens[1], n);
            if (result == -1) {
                printf("Error: Memory allocation failed.\n");
                break;
            }
            if (result == 0) {
                if (!enqueue(&q, tokens[1], n)) {
                    printf("Error: Memory allocation failed.\n");
                    break;
                }
                printf("Waitlisted: %s\n", tokens[1]);
            }
            continue;
        }

        if (count == 2 && strcmp(tokens[0], "X") == 0) {
            if (!isValidName(tokens[1])) {
                printf("Error: Invalid input.\n");
                continue;
            }
            struct Booking *curr = bookings;
            while (curr != NULL && strcmp(curr->name, tokens[1]) != 0) {
                curr = curr->next;
            }
            if (curr != NULL) {
                cancelBooking(seats, &bookings, tokens[1]);
                if (!serveWaitingList(seats, R, C, &q, &bookings)) {
                    printf("Error: Memory allocation failed.\n");
                    break;
                }
            } else if (removeWaitingCustomer(&q, tokens[1])) {
                printf("Removed from waitlist: %s\n", tokens[1]);
                if (!serveWaitingList(seats, R, C, &q, &bookings)) {
                    printf("Error: Memory allocation failed.\n");
                    break;
                }
            } else {
                printf("Error: Booking not found.\n");
            }
            continue;
        }
        printf("Error: Invalid input.\n");
    }
    freeMemory(&q, &bookings);
    return 0;
}
