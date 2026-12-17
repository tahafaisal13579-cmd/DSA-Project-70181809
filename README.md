# DSA Visual Lab

An interactive web app for learning data structures visually. Every data structure is implemented in **C++**, and a small C++ web server sends each step of the algorithm to the browser, where it is animated with a live explanation and the matching code.

**Data Structures Lab Project**
| Name | SAP ID |
|---|---|
| Muhammad Taha Khan | 70181809 |
| Muhammad Rohab Khan | 70180708 |

**Demo video:** https://drive.google.com/file/d/1_3MhIzPaHxBpKyQqgiqM3jZjdeoXVi3I/view?usp=sharing

## Modules
- **Tree Basics** – click any node to see root, parent, child, siblings, leaf, ancestors, descendants, subtree, path, depth, height, level and degree.
- **BST & AVL Trees** – insert, delete (3 cases), search, inorder / preorder / postorder / level-order traversal, and AVL rotations (LL, RR, LR, RL) shown one step at a time.
- **Stack & Queue** – array stack and circular-array queue with overflow, underflow and wrap-around.
- **Linked List** – singly linked list with insert at head / tail / position, delete, search and reverse.

## Project structure
```
DSA-Visual-Lab/
├── tree.h            BST + AVL tree (struct treeNode)
├── linked_list.h     Singly linked list (struct node { int value; node* next; })
├── stack_queue.h     Array stack + circular queue
├── json.h            Helper: records animation steps and sends them as JSON
├── server.cpp        C++ web server: each URL calls one data structure function
├── httplib.h         cpp-httplib library (web server)
├── server.exe        Ready-to-run Windows build
├── build.bat         Compiles server.cpp into server.exe
├── run.bat           Starts server.exe and opens the browser
└── public/           Web page served by the C++ server
    ├── index.html
    ├── style.css
    └── app.js
```

## How to run (Windows)
1. Download or clone this repository.
2. Double-click **run.bat**. Keep the black window open; the app opens at http://localhost:8080.

`server.exe` is already included, so nothing needs to be installed.

## How to rebuild after changing the C++ code
Double-click **build.bat** (uses g++, for example the w64devkit included with the raylib installer), or run:
```
g++ -std=c++17 -O2 -D_WIN32_WINNT=0x0A00 server.cpp -o server.exe -lws2_32 -static
```
Linux / macOS: `g++ -std=c++17 -O2 server.cpp -o server -pthread` then run `./server`.

`httplib.h` is the open-source [cpp-httplib](https://github.com/yhirose/cpp-httplib) library that lets C++ act as a web server.

## How it works
1. The browser sends a request such as `GET /api/tree/insert?v=25`.
2. `server.cpp` calls `insertTree(25)` in `tree.h`.
3. The C++ code runs the real algorithm and records each step (compare, go left, attach, rotate).
4. The page receives the steps as JSON and animates them one by one.

## API
| Request | C++ function |
|---|---|
| `/api/tree/insert?v=25`, `/delete`, `/search` | `insertTree`, `deleteTree`, `searchTree` |
| `/api/tree/traverse?type=inorder` | `traverseTree` (inorder, preorder, postorder, levelorder) |
| `/api/tree/info?id=30` | `nodeInfo` (Tree Basics) |
| `/api/tree/mode?m=avl` or `bst` | `setTreeMode` |
| `/api/stack/push?v=5`, `/pop`, `/peek` | `push`, `pop`, `peek` |
| `/api/queue/enqueue?v=5`, `/dequeue`, `/front` | `enqueue`, `dequeue`, `getFront` |
| `/api/list/head?v=5`, `/tail`, `/at?i=2&v=5`, `/delete`, `/search`, `/reverse` | linked list functions |

## Time complexity
| Structure | Operation | Average | Worst |
|---|---|---|---|
| BST | search / insert / delete | O(log n) | O(n) |
| AVL tree | search / insert / delete | O(log n) | O(log n) |
| Stack / Queue | push, pop, enqueue, dequeue | O(1) | O(1) |
| Linked list | insert at head | O(1) | O(1) |
| Linked list | search, delete, reverse | O(n) | O(n) |
