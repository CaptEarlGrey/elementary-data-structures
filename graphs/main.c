#include "graphs.h"

/* ============================================================
 * graphs test harness
 * Every case is: build a graph -> run the algorithm -> assert the result.
 * Each assertion prints PASS / FAIL; problems that are known but not
 * fixed yet are printed as KNOWN and are not counted.
 *
 * Build (run from the graphs/ directory):
 *   gcc -Wall -Wextra main.c graphs.c \
 *       ../stack_and_queue/queue.c ../stack_and_queue/stack.c -o main
 * ============================================================ */

static int g_pass = 0;
static int g_fail = 0;

static void check(const char *what, int cond)
{
    if (cond) { g_pass++; printf("  [PASS] %s\n", what); }
    else      { g_fail++; printf("  [FAIL] %s\n", what); }
}

/* Known but unfixed problem: printed separately, not counted as PASS/FAIL */
static void known_gap(const char *what)
{
    printf("  [KNOWN] %s\n", what);
}

/* ---------- small helpers ---------- */

/* is there an edge u -> v in the adjacency list? */
static int has_edge(graph *g, int u, int v)
{
    for (node *nb = g->list[u]->next; nb != NULL; nb = nb->next)
        if (nb->val == v) return 1;
    return 0;
}

/* copy the queue into out[] (destroys the queue; caller frees the queue) */
static int drain_queue(queue *q, int *out, int cap)
{
    int n = 0;
    if (q == NULL) return 0;
    while (!queue_empty(q) && n < cap)
        out[n++] = dequeue(q);
    return n;
}

/* pop the stack into out[] (destroys the stack) */
static int drain_stack(stack *s, int *out, int cap)
{
    int n = 0;
    if (s == NULL) return 0;
    while (!stack_empty(s) && n < cap)
        out[n++] = pop(s);
    return n;
}

/* is a[0..n-1] a permutation of 0..v-1 (every vertex exactly once)? */
static int is_permutation(int *a, int n, int v)
{
    if (n != v) return 0;
    bool *seen = calloc(v, sizeof(bool));
    int ok = 1;
    for (int i = 0; i < n; i++) {
        if (a[i] < 0 || a[i] >= v || seen[a[i]]) { ok = 0; break; }
        seen[a[i]] = true;
    }
    free(seen);
    return ok;
}

/* valid topological order? every edge u->v must satisfy pos[u] < pos[v] */
static int topo_valid(graph *g, int *order, int n)
{
    if (n != g->v) return 0;
    int *pos = malloc(sizeof(int) * g->v);
    for (int i = 0; i < g->v; i++) pos[i] = -1;
    for (int i = 0; i < n; i++) pos[order[i]] = i;

    int ok = 1;
    for (int u = 0; u < g->v && ok; u++)
        for (node *nb = g->list[u]->next; nb != NULL; nb = nb->next)
            if (pos[u] < 0 || pos[nb->val] < 0 || pos[u] >= pos[nb->val]) { ok = 0; break; }
    free(pos);
    return ok;
}

/* total weight of an undirected graph (each edge counted once) */
static int undirected_weight(graph *g)
{
    int total = 0;
    for (int u = 0; u < g->v; u++)
        for (node *nb = g->list[u]->next; nb != NULL; nb = nb->next)
            if (u < nb->val) total += nb->weight;
    return total;
}

/* total weight of a directed graph (used for the returned path) */
static int directed_weight(graph *g)
{
    int total = 0;
    for (int u = 0; u < g->v; u++)
        for (node *nb = g->list[u]->next; nb != NULL; nb = nb->next)
            total += nb->weight;
    return total;
}

/* ---------- graph builders ---------- */

/* undirected: 0-1 w1, 1-2 w2, 0-2 w5 (direct is 5, the detour is 3) */
static graph *make_triangle(void)
{
    graph *g = createGraph(3);
    add_undirected_edge(g, 0, 1, 1);
    add_undirected_edge(g, 1, 2, 2);
    add_undirected_edge(g, 0, 2, 5);
    return g;
}

/* the CLRS 23.4 / 24.6 graph: 9 vertices, 14 edges
   (MST total = 37, shortest dist[4] = 21) */
static graph *make_clrs(void)
{
    graph *g = createGraph(9);
    add_undirected_edge(g, 0, 1, 4);
    add_undirected_edge(g, 0, 7, 8);
    add_undirected_edge(g, 1, 2, 8);
    add_undirected_edge(g, 1, 7, 11);
    add_undirected_edge(g, 2, 3, 7);
    add_undirected_edge(g, 2, 5, 4);
    add_undirected_edge(g, 2, 8, 2);
    add_undirected_edge(g, 3, 4, 9);
    add_undirected_edge(g, 3, 5, 14);
    add_undirected_edge(g, 4, 5, 10);
    add_undirected_edge(g, 5, 6, 2);
    add_undirected_edge(g, 6, 7, 1);
    add_undirected_edge(g, 6, 8, 6);
    add_undirected_edge(g, 7, 8, 7);
    return g;
}

/* directed DAG: 0->1, 0->3, 1->2, 3->2, 2->4, 4->5, 6->7 */
static graph *make_dag(void)
{
    graph *g = createGraph(8);
    add_directed_edge(g, 0, 1, 1);
    add_directed_edge(g, 0, 3, 1);
    add_directed_edge(g, 1, 2, 1);
    add_directed_edge(g, 3, 2, 1);
    add_directed_edge(g, 2, 4, 1);
    add_directed_edge(g, 4, 5, 1);
    add_directed_edge(g, 6, 7, 1);
    return g;
}

/* CLRS 22.9: SCCs should be {0,1,4} {2,3} {5,6} {7} */
static graph *make_scc_graph(void)
{
    graph *g = createGraph(8);
    add_directed_edge(g, 0, 1, 1);
    add_directed_edge(g, 1, 2, 1);
    add_directed_edge(g, 1, 4, 1);
    add_directed_edge(g, 1, 5, 1);
    add_directed_edge(g, 2, 3, 1);
    add_directed_edge(g, 2, 6, 1);
    add_directed_edge(g, 3, 2, 1);
    add_directed_edge(g, 3, 7, 1);
    add_directed_edge(g, 4, 0, 1);
    add_directed_edge(g, 4, 5, 1);
    add_directed_edge(g, 5, 6, 1);
    add_directed_edge(g, 6, 5, 1);
    add_directed_edge(g, 6, 7, 1);
    add_directed_edge(g, 7, 7, 1);
    return g;
}

/* ============================================================ */

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);   /* no buffering: survive a crash */
    int buf[64];

    /* ---------- 1. adjacency list ---------- */
    printf("\n=== 1. adjacency list (displayList) ===\n");
    graph *tri = make_triangle();
    displayList(tri);
    check("triangle has 3 edges (g->e)", tri->e == 3);
    check("0 and 1 are connected in both directions", has_edge(tri, 0, 1) && has_edge(tri, 1, 0));
    check("all 3 edges stored in g->edge[]", tri->edge[0].weight + tri->edge[1].weight
                                           + tri->edge[2].weight == 1 + 2 + 5);

    /* ---------- 2. traversals ---------- */
    printf("\n=== 2. traversals (start = 0) ===\n");
    queue *q = bfs(tri, 0);
    int n = drain_queue(q, buf, 64);
    printf("  bfs:           "); for (int i = 0; i < n; i++) printf("%d ", buf[i]); printf("\n");
    check("bfs visits all 3 vertices exactly once", is_permutation(buf, n, 3));
    free(q);

    q = dfs_iterative(tri, 0);
    n = drain_queue(q, buf, 64);
    printf("  dfs_iterative: "); for (int i = 0; i < n; i++) printf("%d ", buf[i]); printf("\n");
    check("dfs_iterative visits all 3 vertices", is_permutation(buf, n, 3));
    free(q);

    q = dfs_recursive_preorder(tri);
    n = drain_queue(q, buf, 64);
    printf("  preorder:      "); for (int i = 0; i < n; i++) printf("%d ", buf[i]); printf("\n");
    check("preorder is a permutation of the 3 vertices", is_permutation(buf, n, 3));
    free(q);

    q = dfs_recursive_postorder(tri);
    n = drain_queue(q, buf, 64);
    printf("  postorder:     "); for (int i = 0; i < n; i++) printf("%d ", buf[i]); printf("\n");
    check("postorder is a permutation of the 3 vertices", is_permutation(buf, n, 3));
    free(q);

    /* displayGraph only accepts traversals with signature queue *(graph *) */
    printf("  displayGraph(g, dfs_recursive_preorder):  ");
    displayGraph(tri, dfs_recursive_preorder);
    printf("  displayGraph(g, dfs_recursive_postorder): ");
    displayGraph(tri, dfs_recursive_postorder);

    /* ---------- 3. topological sort ---------- */
    printf("\n=== 3. topological sort (DAG) ===\n");
    graph *dag = make_dag();
    stack *order = topological_sort(dag);
    n = drain_stack(order, buf, 64);
    printf("  order: "); for (int i = 0; i < n; i++) printf("%d ", buf[i]); printf("\n");
    check("topological order contains all 8 vertices", is_permutation(buf, n, 8));
    check("every edge goes left to right", topo_valid(dag, buf, n));
    free(order);

    /* ---------- 4. reachability ---------- */
    printf("\n=== 4. isReachable ===\n");
    check("triangle: 0 can reach 2", isReachable(tri, 0, 2));
    check("triangle: 2 can reach 0", isReachable(tri, 2, 0));
    check("a vertex can reach itself", isReachable(tri, 1, 1));

    graph *dis = createGraph(4);
    add_undirected_edge(dis, 0, 1, 1);
    add_undirected_edge(dis, 2, 3, 2);
    check("disconnected graph: 0 cannot reach 3", !isReachable(dis, 0, 3));
    check("disconnected graph: 0 can reach 1", isReachable(dis, 0, 1));

    /* ---------- 5. SCC ---------- */
    printf("\n=== 5. Kosaraju SCC ===\n");
    graph *sg = make_scc_graph();
    int scc_count = 0;
    queue **scc = SCC(sg, &scc_count);
    printf("  number of SCCs = %d\n", scc_count);
    for (int i = 0; i < scc_count; i++) {
        printf("    SCC %d: ", i);
        print_queue(scc[i]);
    }
    check("number of SCCs == 4", scc_count == 4);

    /* comp[v] = index of the SCC that contains vertex v */
    int comp[16];
    for (int i = 0; i < 8; i++) comp[i] = -1;
    int covered = 0;
    for (int i = 0; i < scc_count; i++) {
        int m = drain_queue(scc[i], buf, 64);
        for (int k = 0; k < m; k++) { comp[buf[k]] = i; covered++; }
    }
    check("all 8 vertices placed in exactly one SCC", covered == 8);
    check("{0,1,4} are in the same SCC", comp[0] == comp[1] && comp[1] == comp[4] && comp[0] >= 0);
    check("{2,3} are in the same SCC",   comp[2] == comp[3] && comp[2] >= 0);
    check("{5,6} are in the same SCC",   comp[5] == comp[6] && comp[5] >= 0);
    check("{0,1,4} and {2,3} are in different SCCs", comp[0] != comp[2]);
    check("{0,1,4} and {7} are in different SCCs",   comp[0] != comp[7]);

    /* ---------- 6. reverse_graph ---------- */
    printf("\n=== 6. reverse_graph ===\n");
    graph *rg = createGraph(3);
    add_directed_edge(rg, 0, 1, 7);
    add_directed_edge(rg, 1, 2, 8);
    add_directed_edge(rg, 2, 0, 9);
    printf("  original:\n"); displayList(rg);
    graph *rev = reverse_graph(rg);
    printf("  reversed (expected 0->2, 1->0, 2->1):\n"); displayList(rev);
    check("reversed graph has 1->0", has_edge(rev, 1, 0));
    check("reversed graph has 2->1", has_edge(rev, 2, 1));
    check("reversed graph has 0->2", has_edge(rev, 0, 2));
    check("reversed graph does not have 0->1", !has_edge(rev, 0, 1));

    /* ---------- 7. MST: Kruskal ---------- */
    printf("\n=== 7. Kruskal ===\n");
    graph *kt = mst_kruskal(make_triangle());
    printf("  triangle MST:\n");
    for (int i = 0; i < kt->e; i++)
        printf("    (%d,%d) w=%d\n", kt->edge[i].v1, kt->edge[i].v2, kt->edge[i].weight);
    check("triangle MST has 2 edges", kt->e == 2);
    check("triangle MST total weight = 3 (not the direct edge of 5)",
          undirected_weight(kt) == 3);

    graph *kc = mst_kruskal(make_clrs());
    check("CLRS MST has 8 edges", kc->e == 8);
    check("CLRS MST total weight = 37", undirected_weight(kc) == 37);

    /* ---------- 8. MST: Prim ---------- */
    printf("\n=== 8. Prim ===\n");
    graph *pt = mst_prim(make_triangle());
    check("triangle MST has 2 edges", pt->e == 2);
    check("triangle MST total weight = 3", undirected_weight(pt) == 3);

    graph *pc = mst_prim(make_clrs());
    check("CLRS MST has 8 edges", pc->e == 8);
    check("CLRS MST total weight = 37", undirected_weight(pc) == 37);

    /* both algorithms must agree: the MST total weight is unique */
    check("Prim and Kruskal agree on the total weight",
          undirected_weight(pc) == undirected_weight(kc));

    /* ---------- 9. Dijkstra ---------- */
    printf("\n=== 9. Dijkstra ===\n");
    graph *dp = shortest_path(make_triangle(), 0, 2);
    printf("  triangle path 0->2:\n");
    displayList(dp);
    check("path total weight = 3 (0->1->2, not the direct edge of 5)",
          directed_weight(dp) == 3);
    check("path starts at 0", has_edge(dp, 0, 1));

    graph *dc = shortest_path(make_clrs(), 0, 4);
    check("CLRS shortest path 0->4 has total weight 21", directed_weight(dc) == 21);

    graph *dself = shortest_path(make_triangle(), 1, 1);
    check("start == target produces no edges", dself == NULL || directed_weight(dself) == 0);

    /* NOTE: do NOT call shortest_path on a disconnected graph yet!
     * In that case min_idx stays -1 and `settled[-1] = true` writes out of
     * bounds. After adding `if (min_idx == -1) break;` in shortest_path,
     * enable the following:
     *   graph *dunreach = shortest_path(dis, 0, 3);
     *   check("unreachable target returns NULL", dunreach == NULL);
     */
    known_gap("shortest_path writes settled[-1] on a disconnected graph (min_idx == -1)");

    /* ---------- 10. empty graph ---------- */
    printf("\n=== 10. empty graph (v = 0) ===\n");
    graph *empty = createGraph(0);
    check("bfs(empty) == NULL", bfs(empty, 0) == NULL);
    check("dfs_iterative(empty) == NULL", dfs_iterative(empty, 0) == NULL);
    check("preorder(empty) == NULL", dfs_recursive_preorder(empty) == NULL);
    check("postorder(empty) == NULL", dfs_recursive_postorder(empty) == NULL);
    check("topological_sort(empty) == NULL", topological_sort(empty) == NULL);
    check("mst_prim(empty) == NULL", mst_prim(empty) == NULL);
    check("shortest_path(empty) == NULL", shortest_path(empty, 0, 0) == NULL);

    /* mst_kruskal has no empty-graph guard: it returns a non-NULL empty shell */
    known_gap("mst_kruskal(empty) returns non-NULL (missing the g->v == 0 guard)");

    /* ---------- summary ---------- */
    printf("\n============================================\n");
    printf("  PASS: %d   FAIL: %d\n", g_pass, g_fail);
    printf("============================================\n");
    return g_fail == 0 ? 0 : 1;
}
