#include <stdio.h>
#define MAX 7

int visited[MAX] = {0};

void dfs(int adj[][MAX], int n, int v) {
    int i;

    visited[v] = 1;
    printf("%d ", v);

    for (i = 0; i < n; i++) {
        if (adj[v][i] == 1 && visited[i] == 0) {
            dfs(adj, n, i);
        }
    }
}

int main() {
    int adj[MAX][MAX] = {
        {0,1,0,1,0,0,0},
        {1,0,1,1,0,1,1},
        {0,1,0,1,1,1,0},
        {1,1,1,0,1,0,0},
        {0,0,1,1,0,0,1},
        {0,1,1,0,0,0,0},
        {0,1,0,0,1,0,0}
    };

    int i;

    printf("dfs traversal: ");
    dfs(adj, MAX, 0);

    for (i = 0; i < MAX; i++) {
        if (visited[i] == 0) {
            printf("\ngraph is not connected.");
            return 0;
        }
    }

    printf("\ngraph is connected.");

    return 0;
}
