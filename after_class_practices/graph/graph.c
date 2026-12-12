#include "graph.h"
#include "queue.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

node *create_node(int val, int weight) {
    node *n = malloc(sizeof(node));
    n->val = val;
    n->weight = weight;
    n->next = NULL;
    return n;
}

void add_node(node *n, int val, int weight) {
    node *newNode = create_node(val, weight);
    newNode->next = n->next;
    n->next = newNode;
}

graph *create_graph(int v) {
    graph *g = malloc(sizeof(graph));
    g->v = v;
    g->list = malloc(sizeof(node *) * v);
    for (int i = 0; i < v; i++)
        g->list[i] = create_node(i, 0);
    return g;
}

void add_undirected_edge(graph *g, int a, int b, int weight) {
    add_node(g->list[a], b, weight);
    add_node(g->list[b], a, weight);
}

void add_directed_edge(graph *g, int from, int to, int weight) {
    add_node(g->list[from], to, weight);
}

int *bfs(graph *g, int start) {
    bool *visited = calloc(g->v ,sizeof(bool));
    queue *q = malloc(sizeof(queue));
    init_queue(q);
    int *pred = malloc(sizeof(int) * g->v);
    for (int i = 0; i < g->v; i++)
        pred[i] = -1;

    enqueue(q, start);
    visited[start] = true;
    while(!queue_empty(q)) {
        int front = dequeue(q);
        node *curr = g->list[front]->next;
        while(curr != NULL) {
            if(!visited[curr->val]) {
                visited[curr->val] = true;
                pred[curr->val] = front;
                enqueue(q, curr->val);
            }
            curr = curr->next;
        }
    }

    free(visited);
    free(q);
    return pred;
}

void dfs_helper(graph *g, int curr, bool *visited, int *pred) {
    visited[curr] = true;
    node *nb = g->list[curr]->next;
    while(nb != NULL) {
        if(!visited[nb->val]) {
            pred[nb->val] = curr;
            dfs_helper(g, nb->val, visited, pred);
        }
        nb = nb->next;
    }
}

int *dfs(graph *g, int start) {
    bool *visited = calloc(g->v, sizeof(bool));
    int *pred = malloc(sizeof(int) * g->v);
    for (int i = 0; i < g->v; i++)
        pred[i] = -1;

    dfs_helper(g, start, visited, pred);

    free(visited);
    return pred;
}

void print_path(int *pred, int end) {
    if(pred[end] != -1)
        print_path(pred, pred[end]);
    printf("%d ", end);
}

int *topological_sort(graph *g) {
    int *indegree = calloc(g->v ,sizeof(int));
    for (int i = 0; i < g->v; i++) {
        node *curr = g->list[i]->next;
        while(curr != NULL)
            indegree[curr->val]++;
    }
    queue *q = malloc(sizeof(queue));
    init_queue(q);
    int *topo_arr = malloc(sizeof(int) * g->v);
    int idx = 0;

    for (int i = 0; i < g->v; i++){
        if(indegree[i] == 0)
            enqueue(q, i);
    }

    while(!queue_empty(q)) {
        int front = dequeue(q);
        topo_arr[idx++] = front;

        node *curr = g->list[front]->next;
        while(curr != NULL) {
            if(--indegree[curr->val] == 0)
                enqueue(q, curr->val);
            curr = curr->next;
        }
    }

    free(indegree);
    free(q);
    return topo_arr;
}