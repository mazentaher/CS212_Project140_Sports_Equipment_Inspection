#include "EquipmentList.h"

#include <iostream>

using std::cout;
using std::endl;

using std::string;

namespace equipment {

namespace {
node* head = nullptr;
} // namespace

node* firstRecord() {
    return head;
}

struct node* insertatend(int id, string name) {
    struct node* lk = new node;
    lk->id = id;
    lk->name = name;
    lk->condition = "Not Inspected";
    lk->next = NULL;

    if (head == NULL) {
        head = lk;
        return lk;
    }
    struct node* linkedlist = head;
    while (linkedlist->next != NULL)
        linkedlist = linkedlist->next;

    linkedlist->next = lk;
    return lk;
}

void deletenode(int key) {
    struct node* temp = head, * prev = NULL;

    if (temp != NULL && temp->id == key) {
        head = temp->next;
        delete temp;
        return;
    }
    while (temp != NULL && temp->id != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return;

    prev->next = temp->next;
    delete temp;
}

int listsize() {
    int count = 0;
    struct node* p = head;
    while (p != NULL) {
        count++;
        p = p->next;
    }
    return count;
}

void printRecord(struct node* p) {
    cout << "  ID: " << p->id << "  |  Name: " << p->name
         << "  |  Condition: " << p->condition << endl;
}

void printList() {
    if (head == NULL) {
        cout << "No equipment records.\n";
        return;
    }
    struct node* p = head;
    while (p != NULL) {
        printRecord(p);
        p = p->next;
    }
    cout << "Total equipment: " << listsize() << endl;
}

int searchlist(string key) {
    int found = 0;
    struct node* temp = head;
    while (temp != NULL) {
        if (temp->name == key) {
            printRecord(temp);
            found++;
        }
        temp = temp->next;
    }
    return found;
}

int showByCondition(string cond) {
    int found = 0;
    struct node* temp = head;
    while (temp != NULL) {
        if (temp->condition == cond) {
            printRecord(temp);
            found++;
        }
        temp = temp->next;
    }
    return found;
}

void sortLinkedList() {
    struct node* current = head, * index = NULL;
    if (head == NULL) {
        cout << "No equipment to sort.\n";
        return;
    }
    while (current != NULL) {
        index = current->next;
        while (index != NULL) {
            if (current->name > index->name) {
                int tempId = current->id;
                string tempName = current->name;
                string tempCond = current->condition;

                current->id = index->id;
                current->name = index->name;
                current->condition = index->condition;

                index->id = tempId;
                index->name = tempName;
                index->condition = tempCond;
            }
            index = index->next;
        }
        current = current->next;
    }
}

} // namespace equipment
