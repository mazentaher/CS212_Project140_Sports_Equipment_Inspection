#pragma once

#include <string>

namespace equipment {

struct node {
    int id;
    std::string name;
    std::string condition;
    struct node* next;
};

node* firstRecord();
node* insertatend(int id, std::string name);
void deletenode(int key);
int listsize();
void printRecord(node* record);
void printList();
int searchlist(std::string key);
int showByCondition(std::string condition);
void sortLinkedList();

} // namespace equipment
