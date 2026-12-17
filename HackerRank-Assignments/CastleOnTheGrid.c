#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int minimumMoves(int n, char **grid, int startX, int startY, int goalX, int goalY) {
    int queueX[n*n], queueY[n*n];
    int dist[n][n];
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            dist[i][j] = -1;
        }
    }
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    int front = 0, rear = 0;
    queueX[rear] = startX;
    queueY[rear] = startY;
    rear++;
    dist[startX][startY] = 0;
    while(front < rear) {
        int x = queueX[front];
        int y = queueY[front];
        front++;
        if(x == goalX && y == goalY) {
            return dist[x][y];
        }
        for(int d=0; d<4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            while(nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == '.') {
                if(dist[nx][ny] == -1) {
                    dist[nx][ny] = dist[x][y] + 1;
                    queueX[rear] = nx;
                    queueY[rear] = ny;
                    rear++;
                }
                nx += dx[d];
                ny += dy[d];
            }
        }
    }
    return -1;
}

int main() {
    int n;
    scanf("%d", &n);
    char **grid = malloc(n * sizeof(char *));
    for(int i=0; i<n; i++) {
        grid[i] = malloc((n + 1) * sizeof(char));
        scanf("%s", grid[i]);
    }
    int startX, startY, goalX, goalY;
    scanf("%d %d %d %d", &startX, &startY, &goalX, &goalY);
    int result = minimumMoves(n, grid, startX, startY, goalX, goalY);
    printf("%d\n", result);
    for(int i=0; i<n; i++) {
        free(grid[i]);
    }
    free(grid);
    return 0;
}