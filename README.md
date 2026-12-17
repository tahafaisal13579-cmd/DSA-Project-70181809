# DSA Visual Lab: C++ backend + web frontend

Data Structures Lab Project
Muhammad Taha Khan (SAP 70181809) · Muhammad Rohab Khan (SAP 70180708)

## Folder layout (keep it exactly like this)

```
DSA-Visual-Lab/
├── server.cpp        C++ web server: receives requests, calls the data structures
├── tree.h            BST + AVL tree (insert, delete, search, traversals, rotations, tree terms)
├── linked_list.h     Singly linked list: struct node { int value; node* next; }
├── stack_queue.h     Array stack + circular array queue
├── json.h            Helper: records the animation steps and sends them as JSON (not a data structure)
├── httplib.h         cpp-httplib (open-source single-header web server library)
├── build.bat         Compiles server.cpp into server.exe
├── run.bat           Starts server.exe and opens the browser
├── server.exe        Ready-made Windows build
└── public/           The web page (served by the C++ server)
    ├── index.html
    ├── style.css
    └── app.js
```

## Run it

1. Double-click **run.bat**.
2. A black window opens saying the backend is running, and the browser opens http://localhost:8080.
3. Keep the black window open while you use the app. Close it to stop the server.

## Rebuild after changing the C++ code

Double-click **build.bat**, or in the w64devkit terminal run:

```
g++ -std=c++17 -O2 -D_WIN32_WINNT=0x0A00 server.cpp -o server.exe -lws2_32 -static
```

## How the frontend and backend connect

1. You click **Insert 25** in the browser.
2. `app.js` sends `GET /api/tree/insert?v=25` to the C++ server.
3. `server.cpp` calls `tree.insert(25)` in `tree.h`. The C++ code runs the real algorithm and
   records every step (compare, go left, attach, rotate) as JSON.
4. The browser receives the JSON and animates the steps one by one.

## API list

| Request | What C++ does |
|---|---|
| `/api/tree/insert?v=25` / `delete` / `search` | BST/AVL operation with steps |
| `/api/tree/traverse?type=inorder` | inorder, preorder, postorder, levelorder |
| `/api/tree/info?id=3` | Parent, children, depth, height, ancestors... of a node |
| `/api/tree/mode?m=avl` or `bst` | Switch tree type |
| `/api/tree/sample`, `/random`, `/clear`, `/state` | Tree helpers |
| `/api/stack/push?v=5`, `/pop`, `/peek` | Stack |
| `/api/queue/enqueue?v=5`, `/dequeue`, `/front` | Circular queue |
| `/api/list/head?v=5`, `/tail`, `/at?i=2&v=5`, `/delete`, `/search`, `/reverse`, `/clear` | Linked list |
