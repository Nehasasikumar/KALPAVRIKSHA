#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100000
#define MAX_DEPTH 10000

struct Frame {
    int count;
    char *previous;
    int previousLength;
};

void push(struct Frame *stack, int *top, int count, char *current, int length) {
    (*top)++;
    stack[*top].count = count;
    stack[*top].previous = current;
    stack[*top].previousLength = length;
}

struct Frame pop(struct Frame *stack, int *top) {
    struct Frame frame = stack[*top];
    (*top)--;
    return frame;
}

int main() {
    char input[10001];
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    int n = strlen(input);
    if (n > 0 && input[n - 1] == '\n') {
        input[--n] = '\0';
    }
    if (n == 0 || n > 10000) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    struct Frame *stack = malloc(MAX_DEPTH * sizeof(struct Frame));
    if (stack == NULL) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    char *current = malloc(1);
    int length = 0;
    int capacity = 1;
    int top = -1;
    int valid = 1;
    if (current == NULL) {
        free(stack);
        printf("Error: Invalid input.\n");
        return 0;
    }
    for (int i = 0; i < n && valid;) {
        if (islower((unsigned char)input[i])) {
            if (length >= MAX_LENGTH) {
                valid = 0;
                break;
            }
            if (length + 1 >= capacity) {
                int newCapacity = capacity * 2;
                if (newCapacity > MAX_LENGTH + 1)
                    newCapacity = MAX_LENGTH + 1;
                char *temp = realloc(current, newCapacity);
                if (temp == NULL) {
                    valid = 0;
                    break;
                }
                current = temp;
                capacity = newCapacity;
            }
            current[length++] = input[i++];
            current[length] = '\0';
        }
        else if (isdigit((unsigned char)input[i])) {
            if (input[i] == '0') {
                valid = 0;
                break;
            }
            int count = 0;
            while (i < n && isdigit((unsigned char)input[i])) {
                int digit = input[i] - '0';
                if (count > 100000 / 10 ||
                    (count == 100000 / 10 && digit > 100000 % 10)) {
                    valid = 0;
                    break;
                }
                count = count * 10 + digit;
                i++;
            }
            if (!valid || i >= n || input[i] != '[') {
                valid = 0;
                break;
            }
            if (top + 1 >= MAX_DEPTH) {
                valid = 0;
                break;
            }
            push(stack, &top, count, current, length);
            current = malloc(1);
            if (current == NULL) {
                valid = 0;
                break;
            }
            current[0] = '\0';
            length = 0;
            capacity = 1;
            i++;
        }
        else if (input[i] == ']') {
            if (top == -1 || length == 0) {
                valid = 0;
                break;
            }
            struct Frame frame = pop(stack, &top);
            if (length > MAX_LENGTH / frame.count) {
                free(frame.previous);
                valid = 0;
                break;
            }
            int expandedLength = length * frame.count;
            if (frame.previousLength > MAX_LENGTH - expandedLength) {
                free(frame.previous);
                valid = 0;
                break;
            }
            int finalLength = frame.previousLength + expandedLength;
            char *inner = current;
            char *temp = realloc(frame.previous, finalLength + 1);
            if (temp == NULL) {
                free(inner);
                free(frame.previous);
                current = NULL;
                valid = 0;
                break;
            }
            current = temp;
            for (int j = 0; j < frame.count; j++) {
                memcpy(current + frame.previousLength + j * length, inner, length);
            }
            current[finalLength] = '\0';
            free(inner);
            length = finalLength;
            capacity = finalLength + 1;

            i++;
        }
        else {
            valid = 0;
        }
    }
    if (top != -1 || length == 0) {
        valid = 0;
    }
    if (valid) {
        printf("%s\n", current);
    }
    else {
        printf("Error: Invalid input.\n");
    }
    free(current);
    while (top >= 0) {
        free(stack[top].previous);
        top--;
    }
    free(stack);
    return 0;
}
