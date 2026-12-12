#include "graphs.h"

node *createNode(int val, int weight)
{
    node *newNode = malloc(sizeof(node));
    newNode->val = val;
    newNode->weight = weight;
    newNode->next = NULL;
    return newNode;
}

graph *createGraph(int v)
{
    graph *newGraph = malloc(sizeof(graph));
    newGraph->v = v;
    newGraph->e = 0;
    newGraph->edge = malloc(sizeof(Edge) * (v * (v - 1)));
    newGraph->list = malloc(sizeof(node *) * v);
    for (int i = 0; i < v; i++)
        newGraph->list[i] = createNode(i, 0);
    return newGraph;
}

void addNode(node *arr, int val, int weight)
{
    node *n = createNode(val, weight);
    n->next = arr->next;
    arr->next = n;
}

void add_undirected_edge(graph *g, int v1, int v2, int weight)
{
    addNode(g->list[v1], v2, weight);
    addNode(g->list[v2], v1, weight);
    //the following 3 lines are purely intended for MST algorithms
    g->edge[g->e].v1 = v1;
    g->edge[g->e].v2 = v2;
    g->edge[g->e].weight = weight;
    g->e++;
}

void add_directed_edge(graph *g, int from, int to, int weight)
{
    addNode(g->list[from], to, weight);
    g->e++;
}

void displayList(graph *g)
{
    for (int i = 0; i < g->v; i++){
        printf("%d -- ", g->list[i]->val);
        node *curr = g->list[i]->next;
        while(curr != NULL){
            printf("%d(%d) ", curr->val, curr->weight);
            curr = curr->next;
        }
        printf("\n");
    }
}

queue *bfs(graph *g, int start)
{
    if(g == NULL || g->v == 0)
        return NULL;

    bool *visited = calloc(g->v, sizeof(bool));
    queue *q = malloc(sizeof(queue)); // a temporary queue
    queue *traversed = malloc(sizeof(queue)); // the bfs result queue
    init_queue(q);
    init_queue(traversed);

    enqueue(q, start);
    visited[start] = true;
    while(!queue_empty(q)){
        int front = dequeue(q);
        enqueue(traversed, front); // enqueue into bfs result queue
        node *curr = g->list[front]->next;
        while(curr != NULL){
            if(!visited[curr->val]){
                enqueue(q, curr->val);
                visited[curr->val] = true;
            }
            curr = curr->next;
        }
    }

    free(visited);
    free(q);
    return traversed;
}

int *bfs_spanning_tree(graph *g, int start) {
    if(g == NULL || g->v == 0)
        return NULL;

    bool *visited = calloc(g->v, sizeof(int));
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
                enqueue(q, curr->val);
                pred[curr->val] = front;
                visited[curr->val] = true;
            }
            curr = curr->next;
        }
    }

    free(visited);
    free(q);
    return pred;
}

void r_dfs(graph *g, int curr, bool *visited, int *pred) {
    visited[curr] = true;
    node *nb = g->list[curr]->next;
    while(nb != NULL) {
        if(!visited[nb->val]) {
            pred[nb->val] = curr;
            r_dfs(g, nb->val, visited, pred);
        }
        nb = nb->next;
    }
}

int *dfs_spanning_tree(graph *g, int start) {
    if(g == NULL || g->v == 0)
        return NULL;

    bool *visited = calloc(g->v, sizeof(bool));
    int *pred = malloc(sizeof(int) * g->v);
    for (int i = 0; i < g->v; i++)
        pred[i] = -1;

    r_dfs(g, start, visited, pred);

    free(visited);
    return pred;
}

void print_path(int *pred, int end) {
    if(pred[end] != -1)
        print_path(pred, pred[end]);
    printf("%d ", end); // printed on the way back
}

//not recommended
queue *dfs_iterative(graph *g, int start)
{
    if(g == NULL || g->v == 0)
        return NULL;
    
    bool *visited = calloc(g->v, sizeof(bool));
    stack *s = malloc(sizeof(stack));
    queue *traversed = malloc(sizeof(queue));
    init_stack(s);
    init_queue(traversed);

    push(s, start);
    while(!stack_empty(s)){
        int curr = pop(s);
        if(!visited[curr]){
            visited[curr] = true;
            enqueue(traversed, curr);
            //assume first element is a dummy
            node *neighbour = g->list[curr]->next; 
            while(neighbour != NULL){
                if(!visited[neighbour->val])
                    push(s, neighbour->val);
                neighbour = neighbour->next;
            }
        }
    }

    free(visited);
    free(s);
    return traversed;
}

void dfs_recursive_helper_preorder(graph *g, int curr, bool *visited, 
    queue *traversed)
{
    visited[curr] = true;
    enqueue(traversed, curr);
    node *neighbour = g->list[curr]->next;
    while(neighbour != NULL){
        if(!visited[neighbour->val])
            dfs_recursive_helper_preorder(g, neighbour->val, visited, traversed);
        neighbour = neighbour->next;
    }
}

//preorder dfs, nodes enqueued during downward search
queue *dfs_recursive_preorder(graph *g)
{
    if(g == NULL || g->v == 0)
        return NULL;
    
    bool *visited = calloc(g->v, sizeof(bool));
    queue *traversed = malloc(sizeof(queue));
    init_queue(traversed);

    for(int start = 0; start < g->v; start++){
        if(!visited[start])
            dfs_recursive_helper_preorder(g, start, visited, traversed);
    }

    free(visited);
    return traversed;
}

void dfs_recursive_helper_postorder(graph *g, int curr, bool *visited, 
    queue *traversed)
{
    visited[curr] = true;
    node *neighbour = g->list[curr]->next;
    while(neighbour != NULL){
        if(!visited[neighbour->val])
            dfs_recursive_helper_postorder(g, neighbour->val, visited, traversed);
        neighbour = neighbour->next;
    }
    enqueue(traversed, curr);
}

//postorder dfs, nodes enqueued during backtrack
queue *dfs_recursive_postorder(graph *g)
{
    if(g == NULL || g->v == 0)
        return NULL;
    bool *visited = calloc(g->v, sizeof(bool));
    queue *traversed = malloc(sizeof(queue));
    init_queue(traversed);

    for (int start = 0; start < g->v; start++){
        if(!visited[start])
            dfs_recursive_helper_postorder(g, start, visited, traversed);
    }

    free(visited);
    return traversed;
}

void displayGraph(graph *g, queue *(*traverse)(graph *))
{
    if(traverse == NULL)
        return;
    queue *result = traverse(g);
    print_queue(result);
    free(result);
}

//similar to postorder dfs, except backtrack result is pushed into a stack
void topological_sort_helper(graph *g, int curr, bool *visited, stack *sorted)
{
    visited[curr] = true;
    node *neighbour = g->list[curr]->next;
    while(neighbour != NULL){
        if(!visited[neighbour->val])
            topological_sort_helper(g, neighbour->val, visited, sorted);
        neighbour = neighbour->next;
    }
    push(sorted, curr);
}

stack *topological_sort(graph *g)
{
    if(g == NULL || g->v == 0)
        return NULL;
    bool *visited = calloc(g->v, sizeof(bool));
    stack *sorted = malloc(sizeof(stack));
    init_stack(sorted);

    for (int start = 0; start < g->v; start++){
        if(!visited[start])
            topological_sort_helper(g, start, visited, sorted);
    }

    free(visited);
    return sorted;
}

//topological sort using Kahn's algorithm
int *topological_sort_kahn(graph *g){
    if(g == NULL || g->v == 0)
        return NULL;
    //initiate process queue and topological order array
    queue *process = malloc(sizeof(queue));
    init_queue(process);
    int *topo_order = malloc(sizeof(int) * g->v);
    int index = 0; // index for topo_order array
    //initialize in_degree array
    int *in_degree = calloc(g->v, sizeof(int));
    for (int i = 0; i < g->v; i++){
        node *curr = g->list[i]->next;
        while(curr != NULL){
            in_degree[curr->val]++;
            curr = curr->next;
        }
    }
    //enqueue all vertices with 0 in-degree
    for (int i = 0; i < g->v; i++){
        if(in_degree[i] == 0)
            enqueue(process, i);
    }
    //main loop
    while(!queue_empty(process)){
        //dequeue a vertex
        int v = dequeue(process);
        //append it into topo_order array
        topo_order[index++] = v;
        //reduce its outgoing neighbours in-degree by 1
        //enqueue any outgoing neighbours whose in-degree drops to 0
        node *curr = g->list[v]->next;
        while(curr != NULL){
            in_degree[curr->val]--;
            if(in_degree[curr->val] == 0)
                enqueue(process, curr->val);
            curr = curr->next;
        }
    }
    free(process);
    free(in_degree);
    return topo_order;
}

graph *reverse_graph(graph *g)
{
    if(g == NULL || g->v == 0)
        return NULL;
    graph *ng = createGraph(g->v);
    ng->e = g->e;
    for (int i = 0; i < g->v; i++){
        node *curr = g->list[i]->next;
        while(curr != NULL){
            addNode(ng->list[curr->val], i, curr->weight);
            curr = curr->next;
        }
    }
    return ng;
}

//find all strongly-connected-components using Kosaraju's Algorithm
//count is the number of SCCs
queue **SCC(graph *g, int *count)
{
    if(g == NULL || g->v == 0)
        return NULL;
    *count = 0;
    queue *temp = dfs_recursive_postorder(g);
    reverse_queue(temp);
    //queue array to store all SCCs
    queue **scc = calloc(g->v, sizeof(queue *));
    graph *reversed = reverse_graph(g);
    bool *visited = calloc(g->v, sizeof(bool));
    while(!queue_empty(temp)){
        int curr_val = dequeue(temp);
        if(!visited[curr_val]){
            queue *curr = malloc(sizeof(queue));
            init_queue(curr);
            //can also use postorder dfs or bfs, doesn't really matters
            dfs_recursive_helper_preorder(reversed, curr_val, visited, curr);
            scc[*count] = curr;
            (*count)++;
        }
    }
    scc = realloc(scc, sizeof(queue *) * (*count));
    free(temp);
    free(reversed);
    free(visited);
    return scc;
}

//used in qsort() later
int compare_edge(const void *a, const void *b)
{
    Edge e1 = *(const Edge *)a;
    Edge e2 = *(const Edge *)b;
    if(e1.weight < e2.weight)
        return -1;
    if(e1.weight > e2.weight)
        return 1;
    return 0;
}

void isReachable_helper(graph *g, int v1, int v2, bool *visited, bool *reachable)
{
    if(v1 == v2){
        *reachable = true;
        return;
    }
    visited[v1] = true;
    node *neighbour = g->list[v1]->next;
    while(neighbour != NULL){
        if(!visited[neighbour->val])
            isReachable_helper(g, neighbour->val, v2, visited, reachable);
        neighbour = neighbour->next;
    }
}

bool isReachable(graph *g, int v1, int v2)
{
    bool *visited = calloc(g->v, sizeof(bool));
    bool reachable = false;
    isReachable_helper(g, v1, v2, visited, &reachable);
    free(visited);
    return reachable;
}

//minimum spanning tree (Kruskal's algorithm)
graph *mst_kruskal(graph *g)
{
    qsort(g->edge, g->e, sizeof(Edge), compare_edge);
    graph *ng = createGraph(g->v);
    //the mst of a connected graph always have (vertex_count - 1) edges
    ng->edge = malloc(sizeof(Edge) * (g->v - 1));
    for (int i = 0; i < g->e; i++){
        if(!isReachable(ng, g->edge[i].v1, g->edge[i].v2))
            add_undirected_edge(ng, g->edge[i].v1, g->edge[i].v2, 
                g->edge[i].weight);
    }
    return ng;
}

//minimum spanning tree (Prim's algorithm)
graph *mst_prim(graph *g)
{
    if(g == NULL || g->v == 0)
        return NULL;
    graph *ng = createGraph(g->v);
    bool *inTree = calloc(g->v, sizeof(bool));
    inTree[0] = true;
    for (int i = 0; i < g->v - 1; i++){
        int min = INT_MAX;
        int min_from_idx = -1; // inside tree
        int min_to_idx = -1; // outside tree
        for (int j = 0; j < g->v; j++){
            if(inTree[j]){
                node *curr = g->list[j]->next;
                while(curr != NULL){
                    if(min > curr->weight && !inTree[curr->val]){
                        min = curr->weight;
                        min_from_idx = j;
                        min_to_idx = curr->val;
                    }
                    curr = curr->next;
                }
            }
        }
        inTree[min_to_idx] = true;
        add_undirected_edge(ng, min_from_idx, min_to_idx, min);
    }
    free(inTree);
    return ng;
}

//if the distance from (start => u) + (u => v),
//change v's path to start => u => v
//prev[i] = j means the last node in the path to i is j
//relax all the unsettled neighbours of u
void relax_graph(graph *g, int *prev, int *dist_arr, bool *settled, int u)
{
    node *curr = g->list[u]->next;
    while (curr != NULL){
        int v = curr->val;
        if (!settled[v] && dist_arr[u] + curr->weight < dist_arr[v]){
            dist_arr[v] = dist_arr[u] + curr->weight;
            prev[v] = u;
        }
        curr = curr->next;
    }
}

//shortest path (Dijkstra's Algorithm)
graph *shortest_path(graph *g, int u, int v)
{
    if(g == NULL || g->v == 0)
        return NULL;
    int *prev = malloc(sizeof(int) * g->v);
    int *dist_arr = malloc(sizeof(int) * g->v);
    bool *settled = calloc(g->v, sizeof(bool));
    for (int i = 0; i < g->v; i++){
        prev[i] = -1;
        dist_arr[i] = INT_MAX;
    }

    //Dijkstra's algorithm
    dist_arr[u] = 0;
    settled[u] = true;
    for (int i = 0; i < g->v - 1; i++){
        for (int j = 0; j < g->v; j++){
            if(settled[j])
                relax_graph(g, prev, dist_arr, settled, j);
        }
        int min = INT_MAX;
        int min_idx = -1;
        for (int j = 0; j < g->v; j++){
            if(!settled[j] && min > dist_arr[j]){
                min = dist_arr[j];
                min_idx = j;
            }
        }
        settled[min_idx] = true;
    }

    //turn the prev array into an actual graph with a shortest path
    graph *ng = createGraph(g->v);
    int c = v;
    int p = prev[v];
    while(p != -1){
        node *curr = g->list[p]->next;
        while(curr != NULL){
            if(curr->val == c){
                add_directed_edge(ng, p, c, curr->weight);
                break;
            }
            curr = curr->next;
        }
        c = p;
        p = prev[p];
    }
    free(prev);
    free(dist_arr);
    free(settled);
    return ng;
}