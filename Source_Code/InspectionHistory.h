#pragma once

#include <string>

namespace inspectionHistory {

struct result {
    int id;
    std::string oldCondition;
    std::string newCondition;
};

bool stackEmpty();
int stackSize();
void push(result value);
result pop();
void showLastResult();
void displayStack();

} // namespace inspectionHistory
