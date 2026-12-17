// ================= stack_queue.h  -  STACK and QUEUE using arrays =================
#pragma once
#include "json.h"

const int CAPACITY = 8;

// ================= STACK  (LIFO: Last In, First Out) =================
int stackArr[CAPACITY];
int top = -1;

bool isStackEmpty() { return top == -1; }
bool isStackFull()  { return top == CAPACITY - 1; }

void push(int value) {
    top++;
    stackArr[top] = value;
}

int pop() {
    int value = stackArr[top];
    top--;
    return value;
}

int peek() {
    return stackArr[top];
}

// ================= CIRCULAR QUEUE  (FIFO: First In, First Out) =================
int queueArr[CAPACITY];
int front = 0;
int rear = -1;
int queueCount = 0;

bool isQueueEmpty() { return queueCount == 0; }
bool isQueueFull()  { return queueCount == CAPACITY; }

void enqueue(int value) {
    rear = (rear + 1) % CAPACITY;
    queueArr[rear] = value;
    queueCount++;
}

int dequeue() {
    int value = queueArr[front];
    front = (front + 1) % CAPACITY;
    queueCount--;
    return value;
}

int getFront() {
    return queueArr[front];
}

void clearStackAndQueue() {
    top = -1;
    front = 0;
    rear = -1;
    queueCount = 0;
}

// ---------- text for the browser ----------
string stackToText() {
    string items = "";
    for (int i = 0; i <= top; i++) addItem(items, str(stackArr[i]));
    return "{\"items\":[" + items + "],\"top\":" + str(top) + "}";
}

string queueToText() {
    string items = "";
    string slots[CAPACITY];
    for (int i = 0; i < CAPACITY; i++) slots[i] = "null";

    for (int i = 0; i < queueCount; i++) {
        int index = (front + i) % CAPACITY;
        addItem(items, str(queueArr[index]));
        slots[index] = str(queueArr[index]);
    }
    string raw = "";
    for (int i = 0; i < CAPACITY; i++) addItem(raw, slots[i]);

    int shownRear = rear;
    if (queueCount == 0) shownRear = -1;
    return "{\"items\":[" + items + "],\"front\":" + str(front) + ",\"rear\":" + str(shownRear) +
           ",\"size\":" + str(queueCount) + ",\"slots\":[" + raw + "]}";
}
