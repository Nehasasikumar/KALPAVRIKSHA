#include <stdio.h>
#include <stdlib.h>

void findShortestSubarray(int n, long long k, long long *arr) {
    long long *prefix = malloc((n + 1) * sizeof(long long));
    int *deque = malloc((n + 1) * sizeof(int));
    if (prefix == NULL || deque == NULL) {
        printf("Memory allocation failed.\n");
        free(prefix);
        free(deque);
        return;
    }
    prefix[0] = 0;
    for (int i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i] + arr[i];
    }
    int front = 0;
    int back = -1;
    int minLength = n + 1;
    int bestStart = -1;
    int bestEnd = -1;
    long long bestSum = 0;
    for (int i = 0; i <= n; i++) {
        while (front <= back && prefix[i] - prefix[deque[front]] >= k) {
            int start = deque[front];
            int length = i - start;
            long long sum = prefix[i] - prefix[start];
            if (length < minLength || (length == minLength && start < bestStart)) {
                minLength = length;
                bestStart = start;
                bestEnd = i - 1;
                bestSum = sum;
            }
            front++;
        }
        while (front <= back && prefix[i] <= prefix[deque[back]]) {
            back--;
        }
        deque[++back] = i;
    }
    if (bestStart == -1) {
        printf("NOT FOUND\n");
    } else {
        printf("%d %d %d %lld\n", minLength, bestStart, bestEnd, bestSum);
    }
    free(prefix);
    free(deque);
}

int main() {
    int n;
    long long k;
    if (scanf("%d %lld", &n, &k) != 2) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    if (n < 1 || n > 200000 || k <= 0) {
        printf("Error: Invalid input.\n");
        return 0;
    }
    long long *arr = malloc(n * sizeof(long long));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 0;
    }
    for (int i = 0; i < n; i++) {
        if (scanf("%lld", &arr[i]) != 1) {
            printf("Error: Invalid input.\n");
            free(arr);
            return 0;
        }
    }
    findShortestSubarray(n, k, arr);
    free(arr);
    return 0;
}
