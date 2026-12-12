# Graphs

-----------------

## graph traversal

- **preorder DFS (depth first search)**

  - use recursion

  - in each recursion, set current node state to visited

  - enqueue current node into result queue **(during search)**

  - apply DFS on all its unvisited neighbours

- **postorder DFS (depth first search)**

  - use recursion

  - in each recursion, set current node state to visited

  - apply DFS on all its unvisited neighbours

  - enqueue current node into result queue **(during backtrack)**

- **BFS (breadth first search)**

  - use iteration

  - enqueue start node into a helper queue

  - as long as helper queue is not empty, dequeue its front element, enqueue all its unvisited neighbours into the helper queue, then enqueue itself into the result queue

-------------------------------

## graph algorithms

- **topological sort**

  - mostly the same as **postorder DFS**

  - except node should be pushed into a stack rather than enqueued into a queue **(during backtrack)**

- **Kosaraju's Algorithm (SCC - strongly connected component)**

  - use **postorder DFS** to obtain a queue

  - reverse the queue and the original graph

  - dequeue the vertex from the reversed queue one by one, if such vertex is not visited, apply whatever traversal algorithm on this vertex to obtain one SCC , mark all the traversed vertex as visited

  - after queue became empty, all SCCs are obtained

- **Kruskal's Algorithm (MST - minimum spanning tree)**

  - sort all the edges according to their weights (small ~ large) to obtain an edge array

  - iterate through the edge array, add an edge to the MST if it doesn't form a loop with other edges

  > for the MST of a connected graph, `edges_count = vertex_count - 1`

> - **is reachable (used to find whether a loop is formed)**
>
>   - use recursion
>
>   - mostly the same as DFS, but omit the enqueue and add a vertex check at the very front

- **Prim's Algorithm (MST - minimum spanning tree)**

  - create an boolean array to keep track of whether a node is in current mst, initiate start node as true
  - iterate `vertex_count - 1` times, add an edge into the mst each time
    - iterate through all the already in tree vertices, find the smallest `in_tree_vertex to out_tree_vertex` edge, add such edge into the mst

- **Dijkstra's Algorithm (shortest path)**

  - `vertex_count` iterations

    - for each outer iteration, iterate through all the *settled* node, relax the unsettled neighbours of each settled node

    - select the smallest distance from start node, turn it from unsettled to settled

    > use `int *prev` array to represent path 
    >
    > use `int *dist_arr` array to represent shortest distance from start to current
    >
    > use `bool *settled` to keep track of all the settled nodes

  > - relax node
  >
  >   - if `distance(start => u) + distance(u => v) < distance(start => v)`, change v's path to `start => u => v`
  >
  > - settled node
  >
  >   - this path from start to current node is already the shortest, then such node is settled
  >
  >   - in each outer iteration, after relaxing nodes, the smallest unsettled node became settled
