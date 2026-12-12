#ifndef GRAPHS_H
#define GRAPHS_H

#include "../stack_and_queue/queue.h"
#include "../stack_and_queue/stack.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

typedef struct Node {
    int val; //vertex index
    int weight; //vertex weight
    struct Node *next;
} node;

typedef struct {
    int v1, v2, weight;
} Edge; //intended for MST algorithms

typedef struct {
    int v; //number of vertices
    int e; //number of edges
    Edge *edge; //all edges in the graph
    node **list; //adjacency list: an array of linked nodes
} graph;

//basic functions
node *createNode(int val, int weight);
graph *createGraph(int v);
void addNode(node *list, int val, int weight);
void add_undirected_edge(graph *g, int v1,
    int v2, int weight);
void add_directed_edge(graph *g, int from,
    int to, int weight);
void displayList(graph *g);

//traversals
queue *bfs(graph *g, int start);
queue *dfs_iterative(graph *g, int start);

int *bfs_spanning_tree(graph *g, int start);
int *dfs_spanning_tree(graph *g, int start);
void print_path(int *pred, int end);

void dfs_recursive_helper_preorder(graph *g, 
    int curr, bool *visited, queue *traversed);
queue *dfs_recursive_preorder(graph *g);

void dfs_recursive_helper_postorder(graph *g,
    int curr, bool *visited, queue *traversed);
queue *dfs_recursive_postorder(graph *g);

void displayGraph(graph *g, 
    queue *(*traverse)(graph *));

//algorithms
void topological_sort_helper(graph *g, int curr,
    bool *visited, stack *sorted);
stack *topological_sort(graph *g);
int *topological_sort_kahn(graph *g);

graph *reverse_graph(graph *g);
queue **SCC(graph *g, int *count);

int compare_edge(const void *e1, const void *e2);
void isReachable_helper(graph *g, int v1, int v2,
    bool *visited, bool *reachable);
bool isReachable(graph *g, int v1, int v2);
graph *mst_kruskal(graph *g);
graph *mst_prim(graph *g);

void relax_graph(graph *g, int *prev, 
    int *dist_arr, bool *settled, int u);
graph *shortest_path(graph *g, int u, int v);

#endif