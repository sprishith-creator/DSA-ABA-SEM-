# Algorithms

Step-by-step algorithms for the 14 problems. Source files are in the topic folders; problem statements and sample runs are in [README.md](README.md).


## Stack and Queue Applications

### Problem 1: Infix Expression Evaluator using Stacks

**Source:** [`01_Stack_Queue/P01_Infix_Expression_Evaluator.c`](01_Stack_Queue/P01_Infix_Expression_Evaluator.c)

1. Scan the expression left to right, skipping spaces.
2. Operand (multi-digit number): append directly to the postfix output.
3. `(`: push on operator stack. `)`: pop to output until `(` is found; if none is found report mismatched parentheses.
4. Operator: while the stack top has higher precedence (or equal precedence and the new operator is left-associative), pop it to the output; then push the new operator.
5. At the end pop all remaining operators (a leftover `(` is an error).
6. Evaluate postfix: push operands; for each operator pop `b` then `a`, compute `a op b`, push the result. One value must remain.

**Time:** O(n) - every token is pushed and popped at most once  
**Space:** O(n) - operator stack, operand stack and postfix buffer

### Problem 2: Round Robin CPU Scheduler using a Circular Queue

**Source:** [`01_Stack_Queue/P02_Round_Robin_CPU_Scheduler.c`](01_Stack_Queue/P02_Round_Robin_CPU_Scheduler.c)

1. Sort processes by arrival time (stable insertion sort).
2. Enqueue all processes that have arrived at time 0 into the circular queue.
3. If the queue is empty, the CPU is idle: jump the clock to the next arrival and enqueue it.
4. Otherwise dequeue a process, run it for `min(quantum, remaining)` and advance the clock.
5. Enqueue processes that arrived during this slice first, then re-enqueue the current process if it still has remaining time; otherwise record its completion time.
6. Turnaround = CT - AT; Waiting = Turnaround - BT.

**Time:** O(T/q + n) where T is total burst time - every quantum slice is one dequeue/enqueue  
**Space:** O(n) - circular queue and process table


## Trees and Tree Traversals

### Problem 3: Construct Binary Tree from Preorder and Inorder Traversals

**Source:** [`02_Trees_Traversals/P03_Tree_From_Preorder_Inorder.c`](02_Trees_Traversals/P03_Tree_From_Preorder_Inorder.c)

1. The next unused element of preorder is the root of the current subtree.
2. Locate that element in the inorder array between `lo` and `hi`; call its index `k`.
3. Elements `lo..k-1` form the left subtree and `k+1..hi` the right subtree.
4. Recursively build left then right (preorder consumption order).
5. If the root is not found in the inorder range, the traversals are inconsistent - report an error.
6. Traverse the finished tree recursively (postorder, height, leaves) and with a queue (level order).

**Time:** O(n^2) worst case (linear search in inorder at each node); O(n) with a hash map  
**Space:** O(n) for the tree plus O(h) recursion stack

### Problem 4: Iterative Tree Traversals and Zigzag Level Order

**Source:** [`02_Trees_Traversals/P04_Iterative_Traversals_And_Zigzag.c`](02_Trees_Traversals/P04_Iterative_Traversals_And_Zigzag.c)

1. Build the tree with a queue: each dequeued node takes the next two array values as left and right children.
2. Inorder: go left pushing nodes; pop, visit, then move to the right child.
3. Preorder: push root; pop and visit, push right then left child.
4. Postorder: two stacks - the first produces root-right-left order into the second; popping the second gives left-right-root.
5. Zigzag: process the queue level by level, collecting values; print even levels left-to-right and odd levels right-to-left.

**Time:** O(n) for every traversal and for building the tree  
**Space:** O(n) - stacks/queue hold at most O(n) nodes


## Threaded Binary Trees

### Problem 5: Right-Threaded BST with Stack-free Inorder Traversal

**Source:** [`03_Threaded_Binary_Trees/P05_Right_Threaded_BST.c`](03_Threaded_Binary_Trees/P05_Right_Threaded_BST.c)

1. Walk down from the root to find the insertion parent (stop at a right thread).
2. If the new key is smaller, it becomes the left child and its right thread points to the parent.
3. If larger, it becomes the right child and inherits the parent's old right pointer and thread flag; the parent's right becomes a real child link.
4. Inorder: start at the leftmost node; print; if `rthread` follow the thread, otherwise go to the right child and then as far left as possible.

**Time:** Insert O(h), inorder traversal O(n)  
**Space:** O(1) extra for traversal (no stack, no recursion); O(n) for the tree

### Problem 6: Double-Threaded BST with Predecessor/Successor Queries

**Source:** [`03_Threaded_Binary_Trees/P06_Double_Threaded_BST.c`](03_Threaded_Binary_Trees/P06_Double_Threaded_BST.c)

1. Each node has `lthread` and `rthread` flags; a new leaf copies the thread from the parent side it is inserted on and points back to the parent on the other side.
2. Successor: if `rthread` return `right`, else the leftmost node of the right subtree.
3. Predecessor: if `lthread` return `left`, else the rightmost node of the left subtree.
4. Forward inorder: start at leftmost and repeatedly take the successor. Reverse inorder: start at rightmost and repeatedly take the predecessor.
5. Search each query key by descending only through real child links.

**Time:** Insert/search/successor/predecessor O(h); full traversal O(n)  
**Space:** O(1) extra for traversals; O(n) for the tree


## Binary Search Trees (BST)

### Problem 7: BST Insert, Search and Delete with All Deletion Cases

**Source:** [`04_Binary_Search_Trees/P07_BST_Insert_Delete_Search.c`](04_Binary_Search_Trees/P07_BST_Insert_Delete_Search.c)

1. Insert: recurse left/right by comparing keys; ignore duplicates.
2. Search: iterative descent.
3. Delete leaf: remove the node. Delete one child: replace the node by its child. Delete two children: copy the inorder successor (minimum of the right subtree) into the node and delete that successor from the right subtree.
4. Height computed recursively; min/max by walking left-most/right-most.

**Time:** Insert/Search/Delete O(h): O(log n) average, O(n) worst case (skewed)  
**Space:** O(h) recursion stack; O(n) for storage

### Problem 8: BST Queries: LCA, Distance between Nodes and k-th Smallest

**Source:** [`04_Binary_Search_Trees/P08_BST_LCA_Distance_KthSmallest.c`](04_Binary_Search_Trees/P08_BST_LCA_Distance_KthSmallest.c)

1. LCA: starting at the root, if both keys are smaller go left, if both are larger go right; otherwise the current node is the LCA (uses the BST ordering, no parent pointers).
2. Distance = depth(a) + depth(b) - 2 * depth(LCA); depth found by descending from the root.
3. k-th smallest: inorder traversal with a counter that stops as soon as the k-th node is visited.
4. Missing keys / k larger than the tree size are reported.

**Time:** LCA and distance O(h); k-th smallest O(h + k)  
**Space:** O(1) for LCA/distance (iterative); O(h) recursion for k-th smallest


## Graphs and Graph Traversals

### Problem 9: BFS, DFS and Connected Components on an Adjacency List

**Source:** [`05_Graphs_Traversals/P09_BFS_DFS_Connected_Components.c`](05_Graphs_Traversals/P09_BFS_DFS_Connected_Components.c)

1. Store each edge in both lists, inserted in sorted order (duplicate edges ignored) so traversal order is deterministic.
2. BFS: mark the start visited, enqueue; dequeue a vertex, print it and enqueue all unvisited neighbours.
3. DFS: recursively visit unvisited neighbours.
4. Components: for every unvisited vertex start a DFS; each DFS tree is one component.

**Time:** O(V + E) for BFS, DFS and component counting  
**Space:** O(V + E) adjacency list, O(V) queue/visited/recursion

### Problem 10: Shortest Path in a Maze using BFS

**Source:** [`05_Graphs_Traversals/P10_Maze_Shortest_Path_BFS.c`](05_Graphs_Traversals/P10_Maze_Shortest_Path_BFS.c)

1. Treat every open cell as a vertex and every 4-directional move as an edge.
2. BFS from `S` with a queue, storing `dist` and the parent cell of each visited cell.
3. Stop as soon as `E` is reached - BFS guarantees the first arrival is the shortest path.
4. Walk back from `E` through parents, marking cells with `*`, then print the grid.

**Time:** O(R x C) - each cell enqueued at most once  
**Space:** O(R x C) for dist, parent and queue arrays


## Hashing

### Problem 11: Contact Directory using Hashing with Separate Chaining

**Source:** [`06_Hashing/P11_Contact_Directory_Chaining.c`](06_Hashing/P11_Contact_Directory_Chaining.c)

1. Hash function: polynomial rolling hash `h = h*31 + c` over the name, then `h mod 7`.
2. Insert: if the name exists update the phone; otherwise insert a new node at the head of the bucket's linked list.
3. Search: hash, then scan that bucket's list comparing names.
4. Delete: unlink the node from its bucket list.
5. Print each bucket chain and the load factor `n / M`.

**Time:** Average O(1 + n/M) per operation; worst case O(n) if all keys collide  
**Space:** O(M + n) - bucket array plus one node per contact

### Problem 12: Two-Sum in O(n) using Linear Probing

**Source:** [`06_Hashing/P12_Two_Sum_Linear_Probing.c`](06_Hashing/P12_Two_Sum_Linear_Probing.c)

1. Create a table of size `2n + 1` (load factor below 0.5).
2. For each `a[j]` look up `target - a[j]` in the table first.
3. If found, report the stored index and `j`; otherwise insert `a[j]` with its index.
4. Collisions are resolved by linear probing `h = (h + 1) mod M`; hash is `((k mod M) + M) mod M` so negative keys work.
5. Looking up before inserting makes pairs of equal values (3 + 3) work correctly.

**Time:** Expected O(n); worst case O(n^2) if probing degenerates  
**Space:** O(n) for the hash table


## Leftist Trees

### Problem 13: Leftist Min-Heap: Insert, Delete-Min and Merge

**Source:** [`07_Leftist_Trees/P13_Leftist_Heap_Operations.c`](07_Leftist_Trees/P13_Leftist_Heap_Operations.c)

1. npl(NULL) = -1; npl(node) = npl(right child) + 1.
2. merge(a, b): the smaller root becomes the new root; recursively merge its right subtree with the other heap.
3. After merging, if npl(left) < npl(right) swap the children, then update npl - this keeps the right spine short.
4. Insert = merge with a one-node heap. Delete-min = merge(left, right) of the root's children.

**Time:** Merge, insert and delete-min are O(log n) (right spine is at most log(n+1))  
**Space:** O(log n) recursion; O(n) for nodes

### Problem 14: Leftist Heap Sort and k Smallest Elements

**Source:** [`07_Leftist_Trees/P14_Leftist_Heap_Sort_KSmallest.c`](07_Leftist_Trees/P14_Leftist_Heap_Sort_KSmallest.c)

1. Create `n` one-node heaps and put them in a queue.
2. Repeatedly dequeue two heaps, merge them and enqueue the result until one heap remains (exactly n - 1 merges).
3. Repeat delete-min (merge of the two children) n times to output the keys in ascending order.
4. The first `k` extracted keys are the k smallest.

**Time:** Build O(n) (pairwise merging), extraction O(n log n) overall; k smallest alone is O(n + k log n)  
**Space:** O(n) for nodes and the queue
