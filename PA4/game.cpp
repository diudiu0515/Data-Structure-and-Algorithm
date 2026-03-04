#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD 1000000007
#define MAXN 100005
#define INF 1e18

typedef long long ll;

typedef struct {
    int to;
    int next;
} Edge;

Edge edges[MAXN * 2];  // 无向图，每条边存两次
int head[MAXN];
int edge_count;

int t[MAXN];           // 通关时间
ll dist[MAXN];         // 最短距离
int ways[MAXN];        // 方案数
int visited[MAXN];     // Dijkstra访问标记

// 手写最小堆
typedef struct {
    ll dist;
    int node;
} HeapNode;

HeapNode heap[MAXN * 4];  // 堆大小设为4倍节点数，确保足够
int heap_size;

void swap_nodes(int i, int j) {
    HeapNode temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

void heap_up(int idx) {
    while (idx > 1) {
        int parent = idx >> 1;
        if (heap[idx].dist < heap[parent].dist) {
            swap_nodes(idx, parent);
            idx = parent;
        } else {
            break;
        }
    }
}

void heap_down(int idx) {
    while (1) {
        int left = idx << 1;
        int right = left + 1;
        int smallest = idx;
        
        if (left <= heap_size && heap[left].dist < heap[smallest].dist) {
            smallest = left;
        }
        if (right <= heap_size && heap[right].dist < heap[smallest].dist) {
            smallest = right;
        }
        
        if (smallest != idx) {
            swap_nodes(idx, smallest);
            idx = smallest;
        } else {
            break;
        }
    }
}

void heap_push(ll dist, int node) {
    heap_size++;
    heap[heap_size].dist = dist;
    heap[heap_size].node = node;
    heap_up(heap_size);
}

int heap_pop(ll *dist_out, int *node_out) {
    if (heap_size == 0) return 0;
    
    *dist_out = heap[1].dist;
    *node_out = heap[1].node;
    
    heap[1] = heap[heap_size];
    heap_size--;
    heap_down(1);
    
    return 1;
}

// 初始化邻接表
void init_graph(int n) {
    for (int i = 1; i <= n; i++) {
        head[i] = -1;
    }
    edge_count = 0;
}

// 添加边
void add_edge(int u, int v) {
    edges[edge_count].to = v;
    edges[edge_count].next = head[u];
    head[u] = edge_count++;
    
    edges[edge_count].to = u;
    edges[edge_count].next = head[v];
    head[v] = edge_count++;
}

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    
    for (int i = 1; i <= N; i++) {
        scanf("%d", &t[i]);
    }
    
    init_graph(N);
    
    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        add_edge(u, v);
    }
    
    // 初始化距离和方案数
    for (int i = 1; i <= N; i++) {
        dist[i] = INF;
        ways[i] = 0;
        visited[i] = 0;
    }
    
    dist[1] = t[1];
    ways[1] = 1;
    heap_size = 0;
    heap_push(dist[1], 1);
    
    while (1) {
        ll current_dist;
        int u;
        
        if (!heap_pop(&current_dist, &u)) break;
        
        if (visited[u]) continue;
        visited[u] = 1;
        
        if (u == N) break;  // 找到目标节点，可以提前结束
        
        // 遍历邻居
        for (int e = head[u]; e != -1; e = edges[e].next) {
            int v = edges[e].to;
            
            if (visited[v]) continue;
            
            ll new_dist = dist[u] + t[v];
            
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                ways[v] = ways[u];
                heap_push(new_dist, v);
            } else if (new_dist == dist[v]) {
                ways[v] = (ways[v] + ways[u]) % MOD;
            }
        }
    }
    
    printf("%lld\n", dist[N]);
    printf("%d\n", ways[N]);
    
    return 0;
}