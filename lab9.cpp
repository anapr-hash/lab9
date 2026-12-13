#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>
#ifdef _WIN32
#endif

#define SMALL_N 20          

struct Node {
    int count;
    int* next;
};

void generate_adjacency_matrix(int** matrix, int n, int probability, int directed) {
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            matrix[i][j] = 0;

    if (!directed) {
        for (i = 0; i < n; i++)
            for (j = i + 1; j < n; j++)
                if ((rand() % 100 + 1) <= probability) {
                    matrix[i][j] = 1;
                    matrix[j][i] = 1;
                }
    }
    else {
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                if (i != j && (rand() % 100 + 1) <= probability)
                    matrix[i][j] = 1;
    }
}

void print_matrix(int** matrix, int n) {
    int i, j;
    printf("\nМатрица смежности графа G:\n\n     ");
    for (j = 0; j < n; j++) printf("v%-2d ", j + 1);
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("v%-2d |", i + 1);
        for (j = 0; j < n; j++) printf(" %d  ", matrix[i][j]);
        printf("\n");
    }
    printf("\n");
}

void Dist_BFS(int** matrix, int n, int start, int print) {
    int* dist = (int*)malloc(n * sizeof(int));
    std::queue<int> q;
    for (int i = 0; i < n; i++) dist[i] = -1;

    q.push(start);
    dist[start] = 0;
    if (print) printf("Порядок обхода (BFS, матрица):\n\n ");

    while (!q.empty()) {
        int v = q.front(); q.pop();

        if (print) printf("v%d ", v + 1);

        for (int i = 0; i < n; i++)
            if (matrix[v][i] > 0 && dist[i] == -1) {
                q.push(i);
                dist[i] = dist[v] + 1;
            }
    }

    if (print) {
        printf("\n\nРасстояния от вершины v%d (BFS, матрица):\n", start + 1);
        for (int i = 0; i < n; i++) printf("v%d: %d\n", i + 1, dist[i]);
    }
    free(dist);
}

void build_adj_list(int** matrix, int n, Node* adj) {
    for (int i = 0; i < n; i++) {
        adj[i].count = 0;
        adj[i].next = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++)
            if (matrix[i][j] == 1)
                adj[i].next[adj[i].count++] = j;
    }
}

void free_adj_list(Node* adj, int n) {
    for (int i = 0; i < n; i++) free(adj[i].next);
    free(adj);
}

void print_adj_list(Node* adj, int n, const char* name) {
    printf("Список смежности %s:\n", name);
    for (int i = 0; i < n; i++) {
        printf("  %d -> [", i + 1);
        for (int k = 0; k < adj[i].count; k++) {
            printf("%d", adj[i].next[k] + 1);
            if (k < adj[i].count - 1) printf(", ");
        }
        printf("]\n");
    }
    printf("\n");
}

void print_dist(int dist[], int n) {
    for (int i = 0; i < n; i++) printf("v%d: %d\n", i + 1, dist[i]);
}

void Dist_BFS_list(Node* adj, int n, int start, int print) {
    int* dist = (int*)malloc(n * sizeof(int));
    std::queue<int> q;
    for (int i = 0; i < n; i++) dist[i] = -1;

    q.push(start);
    dist[start] = 0;

    if (print) printf("Порядок обхода (BFS, списки): \n\n");

    while (!q.empty()) {
        int v = q.front(); q.pop();

        if (print) printf("v%d ", v + 1);

        for (int k = 0; k < adj[v].count; k++) {
            int u = adj[v].next[k];
            if (dist[u] == -1) {
                q.push(u);
                dist[u] = dist[v] + 1;
            }
        }
    }

    if (print) {
        printf("\n\nРасстояния от вершины v%d (BFS, списки):\n", start + 1);
        print_dist(dist, n);
    }

    free(dist);
}

void dfs(int** matrix, int n, int v, int* dist, int print) {
    for (int i = 0; i < n; i++) {
        if (matrix[v][i] == 1 && (dist[i] == -1 || dist[v] + 1 < dist[i])) {
            int first_visit = (dist[i] == -1);
            dist[i] = dist[v] + 1;
            if (first_visit && print) printf("v%d ", i + 1);
            dfs(matrix, n, i, dist, print);
        }
    }
}

void Dist_DFS(int** matrix, int n, int start, int print) {
    int* dist = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) dist[i] = -1;
    dist[start] = 0;

    if (print) printf("Порядок обхода (DFS, матрица): v%d ", start + 1);
    dfs(matrix, n, start, dist, print);

    if (print) {
        printf("\n\nРасстояния от вершины v%d (DFS, матрица):\n", start + 1);
        print_dist(dist, n);
    }
    free(dist);
}

void dfs_list(Node* adj, int v, int* dist, int print) {
    for (int k = 0; k < adj[v].count; k++) {
        int u = adj[v].next[k];

        if (dist[u] == -1) {
            dist[u] = dist[v] + 1;
            if (print) printf("v%d ", u + 1);
            dfs_list(adj, u, dist, print);
        }
    }
}

void Dist_DFS_list(Node* adj, int n, int start, int print) {
    int* dist = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) dist[i] = -1;
    dist[start] = 0;

    if (print) {
        printf("Порядок обхода (DFS, списки): v%d ", start + 1);
    }
    dfs_list(adj, start, dist, print);

    if (print) {
        printf("\n\nРасстояния от вершины v%d (DFS, списки):\n", start + 1);
        print_dist(dist, n);
    }
    free(dist);
}

void measure_time(int probability, int directed) {
    int sizes[] = { 100, 200, 400, 800, 1200, 1600 };
    int nsizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("\nСравнение времени (старт с вершины 1, p = %d%%):\n\n", probability);
    printf("%-12s %-12s %-12s %-12s %-12s\n",
        "Вершин", "BFS-матр(мс)", "DFS-матр(мс)", "BFS-спис(мс)", "DFS-спис(мс)");

    for (int k = 0; k < nsizes; k++) {
        int m = sizes[k];

        int** h = (int**)malloc(m * sizeof(int*));
        for (int i = 0; i < m; i++)
            h[i] = (int*)calloc(m, sizeof(int));
        generate_adjacency_matrix(h, m, probability, directed);

        Node* hlists = (Node*)malloc(m * sizeof(Node));
        build_adj_list(h, m, hlists);

        int repeat = (m <= 400) ? 20 : (m <= 1200 ? 5 : 2);

        clock_t t1 = clock();
        for (int r = 0; r < repeat; r++) Dist_BFS(h, m, 0, 0);
        double timeBFSm = (double)(clock() - t1) * 1000 / CLOCKS_PER_SEC / repeat;

        clock_t t2 = clock();
        for (int r = 0; r < repeat; r++) Dist_DFS(h, m, 0, 0);
        double timeDFSm = (double)(clock() - t2) * 1000 / CLOCKS_PER_SEC / repeat;

        clock_t t3 = clock();
        for (int r = 0; r < repeat; r++) Dist_BFS_list(hlists, m, 0, 0);
        double timeBFSl = (double)(clock() - t3) * 1000 / CLOCKS_PER_SEC / repeat;

        clock_t t4 = clock();
        for (int r = 0; r < repeat; r++) Dist_DFS_list(hlists, m, 0, 0);
        double timeDFSl = (double)(clock() - t4) * 1000 / CLOCKS_PER_SEC / repeat;

        printf("%-12d %-12.2f %-12.2f %-12.2f %-12.2f\n",
            m, timeBFSm, timeDFSm, timeBFSl, timeDFSl);

        for (int i = 0; i < m; i++) free(h[i]);
        free(h);
        free_adj_list(hlists, m);
    }
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    int n, start, probability;
    int directed = 0;

    printf("Введите количество вершин (от 1 до %d): ", SMALL_N);
    if (scanf_s("%d", &n) != 1 || n < 1 || n > SMALL_N) {
        printf("Неверное число\n");
        return 1;
    }

    printf("Введите вероятность появления ребра (от 0 до 100 %%): ");
    if (scanf_s("%d", &probability) != 1 || probability < 0 || probability > 100) {
        printf("Неверное число\n");
        return 1;
    }

    printf("Тип графа (0 - неориентированный, 1 - ориентированный): ");
    if (scanf_s("%d", &directed) != 1 || (directed != 0 && directed != 1)) {
        printf("Неверное число\n");
        return 1;
    }

    int** matrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        matrix[i] = (int*)calloc(n, sizeof(int));

    printf("\n%s граф\n", directed ? "Ориентированный" : "Неориентированный");

    generate_adjacency_matrix(matrix, n, probability, directed);
    print_matrix(matrix, n);

    int start_ok = 0;
    while (!start_ok) {
        printf("Введите вершину для отсчета: ");
        if (scanf_s("%d", &start) != 1 || start < 1 || start > n) {
            printf("Неверное число. Повторите ввод.\n");
            while (getchar() != '\n');
            continue;
        }

        int degree = 0;
        for (int j = 0; j < n; j++)
            if (matrix[start - 1][j] > 0) degree++;

        if (degree == 0) {
            printf("Вершина v%d изолирована (нет ребер). Выберите другую.\n", start);
            continue;
        }

        start_ok = 1;
    }

    Dist_BFS(matrix, n, start - 1, 1);

    Node* adj = (Node*)malloc(n * sizeof(Node));
    build_adj_list(matrix, n, adj);
    print_adj_list(adj, n, "графа G");

    Dist_BFS_list(adj, n, start - 1, 1);
    Dist_DFS(matrix, n, start - 1, 1);
    Dist_DFS_list(adj, n, start - 1, 1);

    for (int i = 0; i < n; i++) free(matrix[i]);
    free(matrix);
    free_adj_list(adj, n);

    measure_time(probability, directed);

    return 0;
}