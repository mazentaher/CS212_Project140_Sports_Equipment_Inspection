#include "InspectionQueue.h"

#include <iostream>

using std::cout;
using std::endl;

namespace inspectionQueue {

namespace {
int queueArr[queueSize];
int front = -1, rear = -1;
} // namespace

bool isFull() {
    return (rear == queueSize - 1);
}

bool isEmpty() {
    return (front == -1 || front > rear);
}

void enqueue(int val) {
    if (isFull()) {
        cout << "Queue is Full (Overflow)\n";
        return;
    }
    if (front == -1)
        front = 0;
    rear++;
    queueArr[rear] = val;
    cout << "Equipment " << val << " added to the inspection queue.\n";
}

int dequeue() {
    if (isEmpty()) {
        cout << "Queue is Empty (Underflow)\n";
        return -1;
    }
    int val = queueArr[front];
    front++;
    if (front > rear) {
        front = rear = -1;
    }
    return val;
}

int peek() {
    if (isEmpty()) {
        cout << "Queue is Empty\n";
        return -1;
    }
    return queueArr[front];
}

int size() {
    if (isEmpty())
        return 0;
    return (rear - front + 1);
}

bool inQueue(int id) {
    if (isEmpty()) return false;
    for (int i = front; i <= rear; i++)
        if (queueArr[i] == id) return true;
    return false;
}

void display() {
    if (isEmpty()) {
        cout << "Queue is Empty\n";
        return;
    }
    cout << "Queue elements (front -> rear): ";
    for (int i = front; i <= rear; i++) {
        cout << queueArr[i] << " ";
    }
    cout << endl;
}

} // namespace inspectionQueue
