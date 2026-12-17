// ================= demo.cpp =================
// A short console program that tests every data structure in the project.
// Build:  g++ -std=c++17 demo.cpp -o demo.exe
// Run:    demo.exe
#include <iostream>
#include "json.h"
#include "tree.h"
#include "linked_list.h"
#include "stack_queue.h"
using namespace std;

void printInorder(treeNode* n) {
    if (n == NULL) return;
    printInorder(n->left);
    cout << n->value << " ";
    printInorder(n->right);
}

void printPreorder(treeNode* n) {
    if (n == NULL) return;
    cout << n->value << " ";
    printPreorder(n->left);
    printPreorder(n->right);
}

void printList() {
    node* temp = head;
    while (temp != NULL) {
        cout << temp->value << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int main() {
    cout << "========== AVL TREE ==========" << endl;
    int values[] = {10, 20, 30, 25, 28, 5, 40, 35};
    cout << "Insert: ";
    for (int i = 0; i < 8; i++) {
        cout << values[i] << " ";
        insertTree(values[i]);
    }
    cout << endl;
    cout << "Root after rotations: " << root->value << endl;
    cout << "Inorder (sorted):     "; printInorder(root); cout << endl;
    cout << "Preorder:             "; printPreorder(root); cout << endl;
    cout << "Height: " << getHeight(root) - 1 << "   Nodes: " << countNodes(root)
         << "   Leaves: " << countLeaves(root) << endl;
    cout << "Balanced: " << (isBalanced(root) ? "yes" : "no") << endl;
    cout << "Search 35: " << (findNode(35) != NULL ? "found" : "not found") << endl;
    cout << "Search 99: " << (findNode(99) != NULL ? "found" : "not found") << endl;
    deleteTree(25);
    cout << "After deleting 25:    "; printInorder(root); cout << endl;

    cout << endl << "========== PLAIN BST (no balancing) ==========" << endl;
    setTreeMode(false);
    clearTree();
    for (int v = 10; v <= 50; v += 10) insertTree(v);
    cout << "Insert 10 20 30 40 50 -> height " << getHeight(root) - 1
         << ", balanced: " << (isBalanced(root) ? "yes" : "no") << " (skewed)" << endl;
    setTreeMode(true);
    cout << "Same values as AVL    -> height " << getHeight(root) - 1
         << ", balanced: " << (isBalanced(root) ? "yes" : "no") << endl;

    cout << endl << "========== STACK ==========" << endl;
    push(10); push(20); push(30);
    cout << "push 10, 20, 30   top value: " << peek() << endl;
    cout << "pop: " << pop() << "   pop: " << pop() << endl;
    cout << "top value now: " << peek() << endl;
    for (int i = 0; i < 10; i++) {
        if (isStackFull()) { cout << "Stack OVERFLOW after " << top + 1 << " items" << endl; break; }
        push(i);
    }

    cout << endl << "========== CIRCULAR QUEUE ==========" << endl;
    for (int v = 1; v <= 8; v++) enqueue(v * 10);
    cout << "enqueue 10..80   full: " << (isQueueFull() ? "yes" : "no") << endl;
    cout << "dequeue: " << dequeue() << ", " << dequeue() << ", " << dequeue() << endl;
    enqueue(90);
    cout << "enqueue 90 -> stored at index " << rear << " (wrapped around)" << endl;
    cout << "front value: " << getFront() << "   count: " << queueCount << endl;

    cout << endl << "========== LINKED LIST ==========" << endl;
    insertAtTail(12); insertAtTail(7); insertAtTail(25); insertAtTail(3);
    cout << "List:            "; printList();
    insertAtHead(1);
    cout << "Insert head 1:   "; printList();
    insertAtPosition(2, 9);
    cout << "Insert 9 at 2:   "; printList();
    deleteValue(25);
    cout << "Delete 25:       "; printList();
    reverseList();
    cout << "Reverse:         "; printList();
    cout << "Size: " << listSize() << endl;

    return 0;
}
