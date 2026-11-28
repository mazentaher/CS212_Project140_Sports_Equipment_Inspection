#include "InspectionHistory.h"

#include <iostream>

using std::cout;
using std::endl;

namespace inspectionHistory {

namespace {
constexpr int capacity = 100;
result stackArr[capacity];
int top = -1;

bool stackFull() {
    return top == capacity - 1;
}
} // namespace

bool stackEmpty() {
    return top == -1;
}

int stackSize() {
    return top + 1;
}

void push(result value) {
    if (stackFull()) {
        cout << "Stack Overflow! Cannot push element.\n";
    } else {
        top++;
        stackArr[top] = value;
    }
}

result pop() {
    result r = stackArr[top];
    top--;
    return r;
}

void displayStack() {
    if (stackEmpty()) {
        cout << "Stack is empty.\n";
    } else {
        cout << "Inspection results (top to bottom):\n";
        for (int i = top; i >= 0; i--) {
            cout << "  Equipment " << stackArr[i].id << ": "
                 << stackArr[i].oldCondition << " -> " << stackArr[i].newCondition << "\n";
        }
    }
}

void showLastResult() {
    if (stackEmpty()) {
        cout << "Stack is empty. No inspections yet.\n";
        return;
    }
    cout << "Last result (top): Equipment " << stackArr[top].id << ": "
         << stackArr[top].oldCondition << " -> " << stackArr[top].newCondition << endl;
}

} // namespace inspectionHistory
