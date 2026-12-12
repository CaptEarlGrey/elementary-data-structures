#ifndef GRAPH_H
#define GRAPH_H

typedef struct node {
    int val; // current vertex value
    int weight; // current vertex weight
    struct node *next;
} node;

typedef struct {
    int v; // total vertex count
    node **list; // an array of vertices
} graph;

node *create_node(int val, int weight);
graph *create_graph(int v);

void add_node(node *n, int val, int weight);
void add_undirected_edge(graph *g, int a, int b, int weight);
void add_directed_edge(graph *g, int from, int to, int weight);

int *bfs(graph *g, int start);

void dfs_helper(graph *g, int start, int *visited, int *pred);
int *dfs(graph *g, int start);

void print_path(int *pred, int end);

int *topological_sort(graph *g);

#endif