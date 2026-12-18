# Data Structures and Applications - Problem Solving Activity

**Course:** Data Structures and Applications (BCSPCC313) | Dept. of CSE, BIET Davangere | III Semester  
**Language:** C  
**Name:** `<YOUR NAME>` | **USN:** `<YOUR USN>` | **Section:** `<SECTION>`

14 problems, 2 for each of the 7 topics. Build and run any program:

```bash
gcc <file>.c -o prog
./prog < input.txt     # or type the input and press Enter
```

Step-by-step algorithms for every problem are in [ALGORITHMS.md](ALGORITHMS.md).

## Problem Index

| # | Topic | Problem | Source file | Time | Space |
|---|---|---|---|---|---|
| 1 | Stack and Queue Applications | Infix Expression Evaluator using Stacks | [`01_Stack_Queue/P01_Infix_Expression_Evaluator.c`](01_Stack_Queue/P01_Infix_Expression_Evaluator.c) | O(n) | O(n) |
| 2 | Stack and Queue Applications | Round Robin CPU Scheduler using a Circular Queue | [`01_Stack_Queue/P02_Round_Robin_CPU_Scheduler.c`](01_Stack_Queue/P02_Round_Robin_CPU_Scheduler.c) | O(T/q + n) | O(n) |
| 3 | Trees and Tree Traversals | Construct Binary Tree from Preorder and Inorder Traversals | [`02_Trees_Traversals/P03_Tree_From_Preorder_Inorder.c`](02_Trees_Traversals/P03_Tree_From_Preorder_Inorder.c) | O(n^2) | O(n) |
| 4 | Trees and Tree Traversals | Iterative Tree Traversals and Zigzag Level Order | [`02_Trees_Traversals/P04_Iterative_Traversals_And_Zigzag.c`](02_Trees_Traversals/P04_Iterative_Traversals_And_Zigzag.c) | O(n) | O(n) |
| 5 | Threaded Binary Trees | Right-Threaded BST with Stack-free Inorder Traversal | [`03_Threaded_Binary_Trees/P05_Right_Threaded_BST.c`](03_Threaded_Binary_Trees/P05_Right_Threaded_BST.c) | O(h) insert, O(n) traversal | O(1) extra |
| 6 | Threaded Binary Trees | Double-Threaded BST with Predecessor/Successor Queries | [`03_Threaded_Binary_Trees/P06_Double_Threaded_BST.c`](03_Threaded_Binary_Trees/P06_Double_Threaded_BST.c) | O(h) per op, O(n) traversal | O(1) extra |
| 7 | Binary Search Trees (BST) | BST Insert, Search and Delete with All Deletion Cases | [`04_Binary_Search_Trees/P07_BST_Insert_Delete_Search.c`](04_Binary_Search_Trees/P07_BST_Insert_Delete_Search.c) | O(h) | O(h) |
| 8 | Binary Search Trees (BST) | BST Queries: LCA, Distance between Nodes and k-th Smallest | [`04_Binary_Search_Trees/P08_BST_LCA_Distance_KthSmallest.c`](04_Binary_Search_Trees/P08_BST_LCA_Distance_KthSmallest.c) | O(h); k-th O(h+k) | O(h) |
| 9 | Graphs and Graph Traversals | BFS, DFS and Connected Components on an Adjacency List | [`05_Graphs_Traversals/P09_BFS_DFS_Connected_Components.c`](05_Graphs_Traversals/P09_BFS_DFS_Connected_Components.c) | O(V+E) | O(V+E) |
| 10 | Graphs and Graph Traversals | Shortest Path in a Maze using BFS | [`05_Graphs_Traversals/P10_Maze_Shortest_Path_BFS.c`](05_Graphs_Traversals/P10_Maze_Shortest_Path_BFS.c) | O(R*C) | O(R*C) |
| 11 | Hashing | Contact Directory using Hashing with Separate Chaining | [`06_Hashing/P11_Contact_Directory_Chaining.c`](06_Hashing/P11_Contact_Directory_Chaining.c) | O(1) average | O(M+n) |
| 12 | Hashing | Two-Sum in O(n) using Linear Probing | [`06_Hashing/P12_Two_Sum_Linear_Probing.c`](06_Hashing/P12_Two_Sum_Linear_Probing.c) | O(n) expected | O(n) |
| 13 | Leftist Trees | Leftist Min-Heap: Insert, Delete-Min and Merge | [`07_Leftist_Trees/P13_Leftist_Heap_Operations.c`](07_Leftist_Trees/P13_Leftist_Heap_Operations.c) | O(log n) | O(log n) |
| 14 | Leftist Trees | Leftist Heap Sort and k Smallest Elements | [`07_Leftist_Trees/P14_Leftist_Heap_Sort_KSmallest.c`](07_Leftist_Trees/P14_Leftist_Heap_Sort_KSmallest.c) | O(n) build, O(n log n) sort | O(n) |

(n = elements, h = tree height, V/E = vertices/edges, R*C = maze size, M = hash table size, q = time quantum, T = total burst time)


---
## Stack and Queue Applications

### Problem 1: Infix Expression Evaluator using Stacks

**Problem statement:** Read an arithmetic expression in infix form containing non-negative integers, the operators `+ - * / % ^` and parentheses. Convert it to postfix using an operator stack, then evaluate the postfix expression using an operand stack. `^` is right-associative and has the highest precedence. Report errors for mismatched parentheses, invalid characters and division by zero.

**Input format:** One line containing the infix expression.  
**Complexity:** Time O(n) - every token is pushed and popped at most once; Space O(n) - operator stack, operand stack and postfix buffer.

**Sample input**
```text
2 ^ 3 ^ 2 + (15 - 3) * 4
```
**Sample output**
```text
Postfix : 2 3 2 ^ ^ 15 3 - 4 * + 
Result  : 560
```

**Test case (Mixed precedence with parentheses)**
```text
(12 + 8) * 3 - 36 / (2 + 4) ^ 1
```
```text
Postfix : 12 8 + 3 * 36 2 4 + 1 ^ / - 
Result  : 54
```

### Problem 2: Round Robin CPU Scheduler using a Circular Queue

**Problem statement:** Simulate Round Robin CPU scheduling. Given `n` processes with arrival and burst times and a time quantum, use a circular queue as the ready queue. Print the Gantt chart (including CPU idle periods) and compute completion, turnaround and waiting time for each process along with the averages.

**Input format:** First line: `n quantum`. Next `n` lines: `pid arrival_time burst_time`.  
**Complexity:** Time O(T/q + n) where T is total burst time - every quantum slice is one dequeue/enqueue; Space O(n) - circular queue and process table.

**Sample input**
```text
4 3
1 0 5
2 1 3
3 2 8
4 3 6
```
**Sample output**
```text
Time quantum = 3
Gantt chart (start-end : process)
    0-3   : P1
    3-6   : P2
    6-9   : P3
    9-12  : P4
   12-14  : P1
   14-17  : P3
   17-20  : P4
   20-22  : P3

PID  AT  BT  CT  TAT  WT
P1    0   5  14   14   9
P2    1   3   6    5   2
P3    2   8  22   20  12
P4    3   6  20   17  11
Average turnaround time = 14.00
Average waiting time    = 8.50
```

**Test case (CPU idle gap between processes)**
```text
2 3
1 0 2
2 10 2
```
```text
Time quantum = 3
Gantt chart (start-end : process)
    0-2   : P1
    2-10  : IDLE
   10-12  : P2

PID  AT  BT  CT  TAT  WT
P1    0   2   2    2   0
P2   10   2  12    2   0
Average turnaround time = 2.00
Average waiting time    = 0.00
```


---
## Trees and Tree Traversals

### Problem 3: Construct Binary Tree from Preorder and Inorder Traversals

**Problem statement:** Given the preorder and inorder traversals of a binary tree with distinct keys, reconstruct the tree and print its postorder traversal, level-order traversal, height and number of leaf nodes. Detect inconsistent traversals.

**Input format:** First line: `n`. Second line: preorder. Third line: inorder.  
**Complexity:** Time O(n^2) worst case (linear search in inorder at each node); O(n) with a hash map; Space O(n) for the tree plus O(h) recursion stack.

**Sample input**
```text
7
1 2 4 5 3 6 7
4 2 5 1 6 3 7
```
**Sample output**
```text
Postorder   : 4 5 2 6 7 3 1 
Level order : 1 2 3 4 5 6 7 
Height      : 3 (levels)
Leaf nodes  : 4
```

**Test case (Left-skewed tree)**
```text
3
1 2 3
3 2 1
```
```text
Postorder   : 3 2 1 
Level order : 1 2 3 
Height      : 3 (levels)
Leaf nodes  : 1
```

### Problem 4: Iterative Tree Traversals and Zigzag Level Order

**Problem statement:** Build a binary tree from its level-order array (`-1` marks a missing child). Without recursion, print the inorder, preorder and postorder traversals using explicit stacks, and print the zigzag (spiral) level-order traversal using a queue.

**Input format:** First line: `n`. Second line: level-order array of `n` values, `-1` for NULL.  
**Complexity:** Time O(n) for every traversal and for building the tree; Space O(n) - stacks/queue hold at most O(n) nodes.

**Sample input**
```text
11
1 2 3 4 5 -1 6 -1 -1 7 8
```
**Sample output**
```text
Inorder   : 4 2 7 5 8 1 3 6 
Preorder  : 1 2 4 5 7 8 3 6 
Postorder : 4 7 8 5 2 6 3 1 
Zigzag level order:
  Level 0: 1 
  Level 1: 3 2 
  Level 2: 4 5 6 
  Level 3: 8 7 
```

**Test case (Single node)**
```text
1
42
```
```text
Inorder   : 42 
Preorder  : 42 
Postorder : 42 
Zigzag level order:
  Level 0: 42 
```


---
## Threaded Binary Trees

### Problem 5: Right-Threaded BST with Stack-free Inorder Traversal

**Problem statement:** Insert keys into a right-threaded binary search tree in which every NULL right pointer stores a thread to the inorder successor. Print the inorder traversal without recursion or a stack, and display each node's left link and right link type (child or thread).

**Input format:** First line: `n`. Second line: `n` keys.  
**Complexity:** Time Insert O(h), inorder traversal O(n); Space O(1) extra for traversal (no stack, no recursion); O(n) for the tree.

**Sample input**
```text
9
50 30 70 20 40 60 80 35 65
```
**Sample output**
```text
Inorder (no stack, no recursion): 20 30 35 40 50 60 65 70 80 
Node links:
   20 | left=NIL | right=30  (thread)
   30 | left=20  | right=40  (child)
   35 | left=NIL | right=40  (thread)
   40 | left=35  | right=50  (thread)
   50 | left=30  | right=70  (child)
   60 | left=NIL | right=65  (child)
   65 | left=NIL | right=70  (thread)
   70 | left=60  | right=80  (child)
   80 | left=NIL | right=NIL (child)
```

**Test case (Right-skewed, every node reached by thread)**
```text
3
10 20 30
```
```text
Inorder (no stack, no recursion): 10 20 30 
Node links:
   10 | left=NIL | right=20  (child)
   20 | left=NIL | right=30  (child)
   30 | left=NIL | right=NIL (child)
```

### Problem 6: Double-Threaded BST with Predecessor/Successor Queries

**Problem statement:** Build a doubly-threaded BST (NULL left links point to the inorder predecessor and NULL right links to the inorder successor). Print the forward and reverse inorder traversals using only the threads, then answer queries for the predecessor and successor of given keys.

**Input format:** `n`, `n` keys, then `q` and `q` query keys.  
**Complexity:** Time Insert/search/successor/predecessor O(h); full traversal O(n); Space O(1) extra for traversals; O(n) for the tree.

**Sample input**
```text
8
50 30 70 20 40 60 80 35
4
40 80 20 99
```
**Sample output**
```text
Forward inorder : 20 30 35 40 50 60 70 80 
Reverse inorder : 80 70 60 50 40 35 30 20 
Key 40: predecessor = 35, successor = 50
Key 80: predecessor = 70, successor = none
Key 20: predecessor = none, successor = 30
Key 99: not found
```

**Test case (Single node: no predecessor or successor)**
```text
1
10
2
10 5
```
```text
Forward inorder : 10 
Reverse inorder : 10 
Key 10: predecessor = none, successor = none
Key 5: not found
```


---
## Binary Search Trees (BST)

### Problem 7: BST Insert, Search and Delete with All Deletion Cases

**Problem statement:** Implement a binary search tree driven by commands: `I x` insert, `S x` search, `D x` delete (leaf, one child and two children cases are reported), `T` print all three traversals, `H` height, `M` minimum and maximum.

**Input format:** A sequence of commands, one per line.  
**Complexity:** Time Insert/Search/Delete O(h): O(log n) average, O(n) worst case (skewed); Space O(h) recursion stack; O(n) for storage.

**Sample input**
```text
I 50
I 30
I 70
I 20
I 40
I 60
I 80
T
S 40
S 99
D 20
D 30
D 50
T
H
M
```
**Sample output**
```text
Inserted 50
Inserted 30
Inserted 70
Inserted 20
Inserted 40
Inserted 60
Inserted 80
Inorder  : 20 30 40 50 60 70 80 
Preorder : 50 30 20 40 70 60 80 
Postorder: 20 40 30 60 80 70 50 
Search 40: FOUND
Search 99: NOT FOUND
Deleted 20 (leaf node)
Deleted 30 (node with one child)
Deleted 50 (node with two children)
Inorder  : 40 60 70 80 
Preorder : 60 40 70 80 
Postorder: 40 80 70 60 
Height = 3
Min = 40, Max = 80
```

**Test case (Operations on an empty tree)**
```text
T
M
D 5
S 5
```
```text
Inorder  : 
Preorder : 
Postorder: 
Tree is empty
Delete 5: key not present
Search 5: NOT FOUND
```

### Problem 8: BST Queries: LCA, Distance between Nodes and k-th Smallest

**Problem statement:** Insert keys into a BST and answer queries: `L a b` prints the lowest common ancestor of two keys and the number of edges between them, `K k` prints the k-th smallest key.

**Input format:** `n`, `n` keys, `q`, then `q` queries (`L a b` or `K k`).  
**Complexity:** Time LCA and distance O(h); k-th smallest O(h + k); Space O(1) for LCA/distance (iterative); O(h) recursion for k-th smallest.

**Sample input**
```text
9
20 10 30 5 15 25 35 3 7
7
L 3 15
L 5 7
L 25 35
L 3 99
K 1
K 4
K 10
```
**Sample output**
```text
LCA(3,15) = 10, distance = 3
LCA(5,7) = 5, distance = 1
LCA(25,35) = 30, distance = 2
LCA(3,99): one or both keys not in tree
1-th smallest = 3
4-th smallest = 10
10-th smallest: tree has fewer than 10 nodes
```

**Test case (Single node tree)**
```text
1
8
3
L 8 8
K 1
K 2
```
```text
LCA(8,8) = 8, distance = 0
1-th smallest = 8
2-th smallest: tree has fewer than 2 nodes
```


---
## Graphs and Graph Traversals

### Problem 9: BFS, DFS and Connected Components on an Adjacency List

**Problem statement:** Read an undirected graph and store it as sorted adjacency lists. Print the BFS and DFS traversal orders from a start vertex and list every connected component, stating whether the graph is connected.

**Input format:** `V E`, then `E` edges `u v` (0-indexed), then the start vertex.  
**Complexity:** Time O(V + E) for BFS, DFS and component counting; Space O(V + E) adjacency list, O(V) queue/visited/recursion.

**Sample input**
```text
9 8
0 1
0 2
1 3
1 4
2 5
4 6
5 6
7 8
0
```
**Sample output**
```text
Adjacency list:
  0 -> 1 2
  1 -> 0 3 4
  2 -> 0 5
  3 -> 1
  4 -> 1 6
  5 -> 2 6
  6 -> 4 5
  7 -> 8
  8 -> 7
BFS from 0 : 0 1 2 3 4 5 6 
DFS from 0 : 0 1 3 4 6 5 2 
Connected components:
  Component 1: 0 1 3 4 6 5 2 
  Component 2: 7 8 
Total components = 2 (graph is disconnected)
```

**Test case (Single isolated vertex)**
```text
1 0
0
```
```text
Adjacency list:
  0 ->
BFS from 0 : 0 
DFS from 0 : 0 
Connected components:
  Component 1: 0 
Total components = 1 (graph is connected)
```

### Problem 10: Shortest Path in a Maze using BFS

**Problem statement:** A maze is a grid of `.` (open), `#` (wall), `S` (start) and `E` (end). Find the shortest path from `S` to `E` moving up, down, left or right, print its length and draw the path with `*` on the maze. Report when no path exists.

**Input format:** `R C`, then `R` rows of `C` characters.  
**Complexity:** Time O(R x C) - each cell enqueued at most once; Space O(R x C) for dist, parent and queue arrays.

**Sample input**
```text
6 8
S.#.....
..#.###.
.##.#...
....#.#.
.####.#.
......#E
```
**Sample output**
```text
Shortest path length = 18 steps
S.#.....
*.#.###.
*##.#***
*...#*#*
*####*#*
******#E
```

**Test case (Walls fully block the way -> no path)**
```text
3 3
S#.
###
..E
```
```text
No path exists from S to E
```


---
## Hashing

### Problem 11: Contact Directory using Hashing with Separate Chaining

**Problem statement:** Build a phone directory using a hash table of size 7 with separate chaining. Support `I name phone` (insert or update), `S name`, `D name` and `P` (print the table and load factor). Insertion reports when a collision is chained.

**Input format:** Commands, one per line.  
**Complexity:** Time Average O(1 + n/M) per operation; worst case O(n) if all keys collide; Space O(M + n) - bucket array plus one node per contact.

**Sample input**
```text
I Alice 9876543210
I Bob 9123456780
I Charlie 9988776655
I David 9000011111
I Eve 9345678901
I Frank 9456789012
I Heidi 9811122233
I Ivan 9822233344
I Judy 9833344455
S Ivan
S Zoya
I Bob 9111111111
D Alice
D Zoya
P
```
**Sample output**
```text
Inserted Alice -> bucket 4
Inserted Bob -> bucket 3
Inserted Charlie -> bucket 2
Inserted David -> bucket 0
Inserted Eve -> bucket 5
Inserted Frank -> bucket 6
Inserted Heidi -> bucket 4 (collision, chained)
Inserted Ivan -> bucket 4 (collision, chained)
Inserted Judy -> bucket 0 (collision, chained)
Found Ivan: 9822233344
Search Zoya: not found
Updated Bob (bucket 3)
Deleted Alice
Delete Zoya: not found
Hash table (size 7):
  [0] -> Judy:9833344455 -> David:9000011111
  [1]
  [2] -> Charlie:9988776655
  [3] -> Bob:9111111111
  [4] -> Ivan:9822233344 -> Heidi:9811122233
  [5] -> Eve:9345678901
  [6] -> Frank:9456789012
Load factor = 8/7 = 1.14
```

**Test case (Empty table)**
```text
P
S Ann
D Ann
```
```text
Hash table (size 7):
  [0]
  [1]
  [2]
  [3]
  [4]
  [5]
  [6]
Load factor = 0/7 = 0.00
Search Ann: not found
Delete Ann: not found
```

### Problem 12: Two-Sum in O(n) using Linear Probing

**Problem statement:** For several test cases, given an array and a target, find two indices whose values add up to the target in a single pass using a hash table with linear probing (open addressing). Handle negative numbers and duplicates, and report the number of probes used.

**Input format:** `T`; for each case: `n`, the `n` numbers, then the target.  
**Complexity:** Time Expected O(n); worst case O(n^2) if probing degenerates; Space O(n) for the hash table.

**Sample input**
```text
5
4
2 7 11 15
9
3
3 2 4
6
2
3 3
6
3
1 2 3
10
4
-3 4 3 90
0
```
**Sample output**
```text
Case 1: indices (0, 1) -> 2 + 7 = 9 | probes = 2
Case 2: indices (1, 2) -> 2 + 4 = 6 | probes = 3
Case 3: indices (0, 1) -> 3 + 3 = 6 | probes = 2
Case 4: no pair sums to 10 | probes = 4
Case 5: indices (0, 2) -> -3 + 3 = 0 | probes = 3
```

**Test case (Single element)**
```text
1
1
5
10
```
```text
Case 1: no pair sums to 10 | probes = 1
```


---
## Leftist Trees

### Problem 13: Leftist Min-Heap: Insert, Delete-Min and Merge

**Problem statement:** Maintain two leftist min-heaps A and B. Commands: `I A x` insert, `D A` delete-min, `K A` peek, `P A` print the tree with null-path lengths, `M` merge heap B into heap A. Show how merging keeps the leftist property.

**Input format:** Commands, one per line (`I h x`, `D h`, `K h`, `P h`, `M`).  
**Complexity:** Time Merge, insert and delete-min are O(log n) (right spine is at most log(n+1)); Space O(log n) recursion; O(n) for nodes.

**Sample input**
```text
I A 20
I A 5
I A 15
I A 30
I A 10
P A
I B 8
I B 3
I B 25
P B
M
P A
D A
D A
K A
P A
P B
```
**Sample output**
```text
Inserted 20 into A
Inserted 5 into A
Inserted 15 into A
Inserted 30 into A
Inserted 10 into A
Heap A:
    root:5 (npl=1)
        L:20 (npl=0)
        R:10 (npl=0)
            L:15 (npl=0)
                L:30 (npl=0)
Inserted 8 into B
Inserted 3 into B
Inserted 25 into B
Heap B:
    root:3 (npl=1)
        L:8 (npl=0)
        R:25 (npl=0)
Merged heap B into heap A (B is now empty)
Heap A:
    root:3 (npl=1)
        L:5 (npl=1)
            L:10 (npl=1)
                L:15 (npl=0)
                    L:30 (npl=0)
                R:25 (npl=0)
            R:20 (npl=0)
        R:8 (npl=0)
Deleted min 3 from A
Deleted min 5 from A
Min of A = 8
Heap A:
    root:8 (npl=1)
        L:10 (npl=1)
            L:15 (npl=0)
                L:30 (npl=0)
            R:25 (npl=0)
        R:20 (npl=0)
Heap B:
    (empty)
```

**Test case (Operations on an empty heap)**
```text
D A
K A
P A
```
```text
Delete-min on A: heap is empty
Heap A is empty
Heap A:
    (empty)
```

### Problem 14: Leftist Heap Sort and k Smallest Elements

**Problem statement:** Given `n` numbers, build a leftist heap in linear time by repeatedly merging pairs of heaps taken from a queue, then extract all elements to produce the sorted order and print the `k` smallest.

**Input format:** `n`, the `n` numbers, then `k`.  
**Complexity:** Time Build O(n) (pairwise merging), extraction O(n log n) overall; k smallest alone is O(n + k log n); Space O(n) for nodes and the queue.

**Sample input**
```text
8
42 7 19 3 88 25 1 60
3
```
**Sample output**
```text
Built leftist heap with 7 pairwise merges (root = 1, npl = 1)
Sorted ascending: 1 3 7 19 25 42 60 88 
3 smallest      : 1 3 7 
```

**Test case (Single element)**
```text
1
9
1
```
```text
Built leftist heap with 0 pairwise merges (root = 9, npl = 0)
Sorted ascending: 9 
1 smallest      : 9 
```


---
## Learning Outcomes

- Applied stacks and queues to expression evaluation and CPU scheduling.
- Built and traversed trees recursively, iteratively and with threads.
- Implemented BST insert/search/delete and LCA, distance and rank queries.
- Used BFS and DFS for traversal, components and shortest paths.
- Resolved hash collisions with chaining and linear probing.
- Implemented a mergeable priority queue using leftist trees.
