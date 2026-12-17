// ================= linked_list.h  -  SINGLY LINKED LIST =================
#pragma once
#include "json.h"

struct node {
    int value;
    node* next;
};

node* head = NULL;

// ---------- helpers ----------
int listSize() {
    int count = 0;
    node* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

string listToText() {
    string items = "";
    node* temp = head;
    while (temp != NULL) {
        addItem(items, str(temp->value));
        temp = temp->next;
    }
    return "[" + items + "]";
}

void showList(string message, string type = "") {
    addStep(message, type, ",\"list\":" + listToText());
}

// ================= INSERT AT HEAD   O(1) =================
void insertAtHead(int value) {
    startSteps();

    node* newNode = new node;
    newNode->value = value;
    newNode->next = head;
    head = newNode;

    color(0, "new");
    showList("newNode->next = head, then head = newNode. " + str(value) + " is the new HEAD (O(1))", "ok");
}

// ================= INSERT AT TAIL   O(n) =================
void insertAtTail(int value) {
    startSteps();

    node* newNode = new node;
    newNode->value = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        color(0, "new");
        showList("List was empty, so the new node becomes the HEAD", "ok");
        return;
    }

    node* temp = head;
    int i = 0;
    color(i, "visit"); label(i, "temp");
    showList("temp = head (" + str(temp->value) + ")");

    while (temp->next != NULL) {
        temp = temp->next;
        i++;
        clearColors(); clearLabels();
        color(i, "visit"); label(i, "temp");
        showList("temp = temp->next (" + str(temp->value) + ")");
    }

    temp->next = newNode;
    clearColors(); clearLabels();
    color(i + 1, "new");
    showList("temp->next was NULL, so temp->next = newNode", "ok");
}

// ================= INSERT AT POSITION   O(n)     (position 0 = head) =================
void insertAtPosition(int position, int value) {
    if (position == 0) {
        insertAtHead(value);
        return;
    }
    startSteps();

    node* temp = head;
    color(0, "visit"); label(0, "temp");
    showList("temp = head (" + str(temp->value) + ")");
    for (int i = 1; i < position; i++) {
        temp = temp->next;
        clearColors(); clearLabels();
        color(i, "visit"); label(i, "temp");
        showList("temp = temp->next (" + str(temp->value) + ")");
    }

    node* newNode = new node;
    newNode->value = value;
    newNode->next = temp->next;
    temp->next = newNode;

    clearColors(); clearLabels();
    color(position, "new");
    showList("newNode->next = temp->next, then temp->next = newNode. Inserted at position " + str(position), "ok");
}

// ================= DELETE A VALUE   O(n) =================
void deleteValue(int value) {
    startSteps();

    if (head == NULL) {
        showList("List is empty", "err");
        return;
    }

    color(0, "visit"); label(0, "temp");
    showList("Check head: " + str(head->value));
    if (head->value == value) {
        color(0, "del");
        showList("Found it in the head node");
        node* temp = head;
        head = head->next;
        delete temp;
        clearColors(); clearLabels();
        showList("head = head->next, then delete the old head", "ok");
        return;
    }

    node* temp = head;
    int i = 0;
    while (temp->next != NULL) {
        clearColors(); clearLabels();
        color(i + 1, "visit"); label(i, "temp"); label(i + 1, "temp->next");
        showList("Check " + str(temp->next->value));

        if (temp->next->value == value) {
            color(i + 1, "del");
            showList("Found it");
            node* toDelete = temp->next;
            temp->next = toDelete->next;
            delete toDelete;
            clearColors(); clearLabels();
            showList("temp->next = toDelete->next, then delete it. " + str(value) + " removed", "ok");
            return;
        }
        temp = temp->next;
        i++;
    }
    clearColors(); clearLabels();
    showList(str(value) + " not found (reached NULL)", "err");
}

// ================= SEARCH   O(n) =================
void searchValue(int value) {
    startSteps();

    node* temp = head;
    int position = 0;
    while (temp != NULL) {
        clearColors(); clearLabels();
        color(position, "visit"); label(position, "temp");
        showList("Check position " + str(position) + ": " + str(temp->value));

        if (temp->value == value) {
            color(position, "found");
            showList("Found " + str(value) + " at position " + str(position), "ok");
            return;
        }
        temp = temp->next;
        position++;
    }
    clearColors(); clearLabels();
    showList(str(value) + " not found (reached NULL)", "err");
}

// ================= REVERSE   O(n) =================
void reverseList() {
    startSteps();

    if (head == NULL || head->next == NULL) {
        showList("Nothing to reverse");
        return;
    }

    string before = listToText();
    node* prev = NULL;
    node* temp = head;
    node* nextNode = NULL;
    int i = 0;

    while (temp != NULL) {
        clearColors(); clearLabels();
        for (int k = 0; k < i; k++) color(k, "found");
        color(i, "visit"); label(i, "temp");
        if (i > 0) label(i - 1, "prev");
        string prevText = "NULL";
        if (prev != NULL) prevText = str(prev->value);
        addStep("temp = " + str(temp->value) + ": flip its arrow to point to prev (" + prevText + ")",
                "", ",\"list\":" + before);

        nextNode = temp->next;
        temp->next = prev;
        prev = temp;
        temp = nextNode;
        i++;
    }
    head = prev;

    clearColors(); clearLabels();
    for (int k = 0; k < i; k++) color(k, "new");
    showList("head = prev. The list is reversed", "ok");
}

// ================= CLEAR   (delete every node) =================
void clearList() {
    startSteps();
    while (head != NULL) {
        node* temp = head;
        head = head->next;
        delete temp;
    }
    showList("List cleared", "head");
}
