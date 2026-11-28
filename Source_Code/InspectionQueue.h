#pragma once

namespace inspectionQueue {

constexpr int queueSize = 5;

bool isFull();
bool isEmpty();
void enqueue(int val);
int dequeue();
int peek();
int size();
bool inQueue(int id);
void display();

} // namespace inspectionQueue
