#include "graphs.h"

int main(){
    graph *g = createGraph(5);
    add_directed_edge(g, 0, 1, 1);
    add_directed_edge(g, 0, 2, 1);
    add_directed_edge(g, 1, 3, 1);
    add_directed_edge(g, 1, 4, 1);
    add_directed_edge(g, 2, 1, 1);
    add_directed_edge(g, 2, 3, 1);
    add_directed_edge(g, 3, 4, 1);

    displayList(g);
    int *topo_order = topological_sort_kahn(g);
    for(int i = 0; i < g->v; i++)
        printf("%d ", topo_order[i]);
    printf("\n\n");

    graph *g2 = createGraph(7);
    add_undirected_edge(g2, 0, 1, 1);
    add_undirected_edge(g2, 0, 3, 1);
    add_undirected_edge(g2, 0, 4, 1);
    add_undirected_edge(g2, 1, 2, 1);
    add_undirected_edge(g2, 1, 4, 1);
    add_undirected_edge(g2, 2, 4, 1);
    add_undirected_edge(g2, 2, 5, 1);
    add_undirected_edge(g2, 2, 6, 1);
    add_undirected_edge(g2, 3, 4, 1);
    add_undirected_edge(g2, 4, 5, 1);
    add_undirected_edge(g2, 5, 6, 1);

    int *bfs_st = bfs_spanning_tree(g2, 0);
    for (int i = 0; i < g2->v; i++)
        printf("%d ", bfs_st[i]);
    printf("\n");
    print_path(bfs_st, 5);
    printf("\n\n");

    graph *g3 = createGraph(5);
    add_undirected_edge(g3, 0, 1, 1);
    add_undirected_edge(g3, 0, 2, 1);
    add_undirected_edge(g3, 1, 3, 1);
    add_undirected_edge(g3, 1, 4, 1);
    int *dfs_st = dfs_spanning_tree(g3, 0);
    for (int i = 0; i < g3->v; i++)
        printf("%d ", dfs_st[i]);
    printf("\n");
    print_path(dfs_st, 4);
    printf("\n");

    return 0;
}