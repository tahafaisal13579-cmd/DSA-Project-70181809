// =============================================================
//  server.cpp  -  connects the C++ data structures to the web page
//
//  The browser asks for a web address, for example:
//        /api/tree/insert?v=25
//  This file calls the matching C++ function  ->  insertTree(25)
//  and sends back the recorded steps so the page can animate them.
//
//  Build:  g++ -std=c++17 -O2 -D_WIN32_WINNT=0x0A00 server.cpp -o server.exe -lws2_32 -static
//  Run:    server.exe   then open  http://localhost:8080
// =============================================================
#include "httplib.h"      // free library that turns this program into a small web server
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "json.h"
#include "tree.h"
#include "linked_list.h"
#include "stack_queue.h"
using namespace std;

httplib::Server server;

// ---------- helpers ----------
// read a number from the address, e.g. ?v=25   (returns false if missing or not a number)
bool readNumber(const httplib::Request& request, string name, int& number) {
    if (!request.has_param(name)) return false;
    string text = request.get_param_value(name);
    if (text == "" || text.length() > 6) return false;
    for (int i = 0; i < (int)text.length(); i++) {
        if (i == 0 && text[i] == '-') continue;
        if (text[i] < '0' || text[i] > '9') return false;
    }
    number = stoi(text);
    return true;
}

void send(httplib::Response& response, string text) {
    response.set_content(text, "application/json");
}

string stackQueueReply(string message, string type, string animation) {
    return "{\"ok\":true,\"msg\":" + quote(message) + ",\"cls\":" + quote(type) +
           ",\"anim\":" + quote(animation) + ",\"stack\":" + stackToText() +
           ",\"queue\":" + queueToText() + "}";
}

string listReply() {
    return "{\"ok\":true,\"steps\":[" + steps + "],\"list\":" + listToText() + "}";
}

int main() {
    srand(time(0));

    // a starting tree and list so the pages are not empty
    loadSampleTree();
    insertAtTail(12); insertAtTail(7); insertAtTail(25); insertAtTail(3);

    // only one request at a time (keeps the data structures safe)
    server.new_task_queue = [] { return new httplib::ThreadPool(1); };

    server.Get("/api/ping", [](const httplib::Request&, httplib::Response& res) {
        send(res, "{\"ok\":true,\"backend\":\"C++\"}");
    });

    // ===================== TREE =====================
    server.Get("/api/tree/state", [](const httplib::Request&, httplib::Response& res) {
        startSteps();
        send(res, treeReply());
    });
    server.Get("/api/tree/insert", [](const httplib::Request& req, httplib::Response& res) {
        int v;
        if (!readNumber(req, "v", v) || v < -999 || v > 999) return send(res, errorReply("Enter a number between -999 and 999"));
        if (countNodes(root) >= 40) return send(res, errorReply("Tree limit is 40 nodes for this demo"));
        insertTree(v);
        send(res, treeReply());
    });
    server.Get("/api/tree/delete", [](const httplib::Request& req, httplib::Response& res) {
        int v;
        if (!readNumber(req, "v", v)) return send(res, errorReply("Enter a number"));
        deleteTree(v);
        send(res, treeReply());
    });
    server.Get("/api/tree/search", [](const httplib::Request& req, httplib::Response& res) {
        int v;
        if (!readNumber(req, "v", v)) return send(res, errorReply("Enter a number"));
        searchTree(v);
        send(res, treeReply());
    });
    server.Get("/api/tree/traverse", [](const httplib::Request& req, httplib::Response& res) {
        traverseTree(req.get_param_value("type"));
        send(res, treeReply());
    });
    server.Get("/api/tree/random", [](const httplib::Request&, httplib::Response& res) {
        randomTree();
        send(res, treeReply());
    });
    server.Get("/api/tree/sample", [](const httplib::Request&, httplib::Response& res) {
        loadSampleTree();
        send(res, treeReply());
    });
    server.Get("/api/tree/clear", [](const httplib::Request&, httplib::Response& res) {
        clearTree();
        send(res, treeReply());
    });
    server.Get("/api/tree/mode", [](const httplib::Request& req, httplib::Response& res) {
        setTreeMode(req.get_param_value("m") != "bst");
        send(res, treeReply());
    });
    server.Get("/api/tree/info", [](const httplib::Request& req, httplib::Response& res) {
        int v = -100000;
        readNumber(req, "id", v);
        send(res, nodeInfo(v));
    });

    // ===================== STACK & QUEUE =====================
    server.Get("/api/sq/state", [](const httplib::Request&, httplib::Response& res) {
        send(res, stackQueueReply("", "", "none"));
    });
    server.Get("/api/stack/push", [](const httplib::Request& req, httplib::Response& res) {
        int v;
        if (!readNumber(req, "v", v)) return send(res, errorReply("Missing value"));
        if (isStackFull()) return send(res, stackQueueReply("Stack OVERFLOW: it can only hold " + str(CAPACITY) + " values", "err", "overflow"));
        push(v);
        send(res, stackQueueReply("push(" + str(v) + "): top++, stackArr[top] = " + str(v), "ok", "push"));
    });
    server.Get("/api/stack/pop", [](const httplib::Request&, httplib::Response& res) {
        if (isStackEmpty()) return send(res, stackQueueReply("Stack UNDERFLOW: nothing to pop", "err", "underflow"));
        int v = pop();
        send(res, stackQueueReply("pop() returned " + str(v) + ", then top--", "ok", "pop"));
    });
    server.Get("/api/stack/peek", [](const httplib::Request&, httplib::Response& res) {
        if (isStackEmpty()) return send(res, stackQueueReply("Stack is empty", "err", "none"));
        send(res, stackQueueReply("peek(): the top value is " + str(peek()), "", "peek"));
    });
    server.Get("/api/queue/enqueue", [](const httplib::Request& req, httplib::Response& res) {
        int v;
        if (!readNumber(req, "v", v)) return send(res, errorReply("Missing value"));
        if (isQueueFull()) return send(res, stackQueueReply("Queue OVERFLOW: it can only hold " + str(CAPACITY) + " values", "err", "overflow"));
        enqueue(v);
        send(res, stackQueueReply("enqueue(" + str(v) + "): rear = (rear + 1) % 8, queueArr[rear] = " + str(v), "ok", "enqueue"));
    });
    server.Get("/api/queue/dequeue", [](const httplib::Request&, httplib::Response& res) {
        if (isQueueEmpty()) return send(res, stackQueueReply("Queue UNDERFLOW: nothing to dequeue", "err", "underflow"));
        int v = dequeue();
        send(res, stackQueueReply("dequeue() removed " + str(v) + ", then front = (front + 1) % 8", "ok", "dequeue"));
    });
    server.Get("/api/queue/front", [](const httplib::Request&, httplib::Response& res) {
        if (isQueueEmpty()) return send(res, stackQueueReply("Queue is empty", "err", "none"));
        send(res, stackQueueReply("getFront(): the first value is " + str(getFront()), "", "front"));
    });
    server.Get("/api/sq/clear", [](const httplib::Request&, httplib::Response& res) {
        clearStackAndQueue();
        send(res, stackQueueReply("Cleared both", "head", "clear"));
    });

    // ===================== LINKED LIST =====================
    server.Get("/api/list/state", [](const httplib::Request&, httplib::Response& res) {
        startSteps();
        send(res, listReply());
    });
    server.Get("/api/list/head", [](const httplib::Request& req, httplib::Response& res) {
        int v;
        if (!readNumber(req, "v", v)) return send(res, errorReply("Type a value first"));
        if (listSize() >= 10) return send(res, errorReply("List limit is 10 nodes for this demo"));
        insertAtHead(v);
        send(res, listReply());
    });
    server.Get("/api/list/tail", [](const httplib::Request& req, httplib::Response& res) {
        int v;
        if (!readNumber(req, "v", v)) return send(res, errorReply("Type a value first"));
        if (listSize() >= 10) return send(res, errorReply("List limit is 10 nodes for this demo"));
        insertAtTail(v);
        send(res, listReply());
    });
    server.Get("/api/list/at", [](const httplib::Request& req, httplib::Response& res) {
        int v, position;
        if (!readNumber(req, "v", v)) return send(res, errorReply("Type a value first"));
        if (!readNumber(req, "i", position) || position < 0 || position > listSize())
            return send(res, errorReply("Position must be between 0 and " + str(listSize())));
        if (listSize() >= 10) return send(res, errorReply("List limit is 10 nodes for this demo"));
        insertAtPosition(position, v);
        send(res, listReply());
    });
    server.Get("/api/list/delete", [](const httplib::Request& req, httplib::Response& res) {
        int v;
        if (!readNumber(req, "v", v)) return send(res, errorReply("Type a value first"));
        deleteValue(v);
        send(res, listReply());
    });
    server.Get("/api/list/search", [](const httplib::Request& req, httplib::Response& res) {
        int v;
        if (!readNumber(req, "v", v)) return send(res, errorReply("Type a value first"));
        searchValue(v);
        send(res, listReply());
    });
    server.Get("/api/list/reverse", [](const httplib::Request&, httplib::Response& res) {
        reverseList();
        send(res, listReply());
    });
    server.Get("/api/list/clear", [](const httplib::Request&, httplib::Response& res) {
        clearList();
        send(res, listReply());
    });

    // ===================== THE WEB PAGE =====================
    if (!server.set_mount_point("/", "./public")) {
        cout << "ERROR: the 'public' folder was not found next to server.exe\n";
        return 1;
    }

    cout << "=============================================\n";
    cout << "  DSA Visual Lab - C++ backend is running\n";
    cout << "  Open:  http://localhost:8080\n";
    cout << "  Keep this window open. Close it to stop.\n";
    cout << "=============================================\n";
    server.listen("127.0.0.1", 8080);
    return 0;
}
