#include "InspectionSystem.h"

#include "EquipmentIndex.h"
#include "EquipmentList.h"
#include "InspectionHistory.h"
#include "InspectionQueue.h"

#include <iostream>

using std::cin;
using std::cout;
using std::endl;
using std::string;

namespace inspection {

int readNumber() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Enter a number: ";
    }
    return x;
}

void addEquipment(int id, string name) {
    if (id <= 0) {
        cout << "ID must be a positive number.\n";
        return;
    }
    if (equipmentIndex::findRecord(id) != nullptr) {
        cout << "Duplicate ID! Equipment " << id << " already exists.\n";
        return;
    }
    equipment::node* record = equipment::insertatend(id, name);
    equipmentIndex::addRecord(record);
    cout << "Equipment " << id << " (" << name << ") added.\n";
}

void deleteEquipment(int id) {
    if (equipmentIndex::findRecord(id) == nullptr) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    if (inspectionQueue::inQueue(id)) {
        cout << "Cannot delete: equipment " << id << " is waiting for inspection.\n";
        return;
    }
    equipmentIndex::removeRecord(id);
    equipment::deletenode(id);
    cout << "Equipment " << id << " deleted.\n";
}

void updateEquipment(int id) {
    equipment::node* record = equipmentIndex::findRecord(id);
    if (record == nullptr) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    cout << "Enter new name: ";
    cin >> record->name;
    cout << "Equipment " << id << " updated (ID stays the same).\n";
}

void findById(int id) {
    equipment::node* record = equipmentIndex::findRecord(id);
    if (record == nullptr)
        cout << "Equipment " << id << " not found.\n";
    else
        equipment::printRecord(record);
}

void sendForInspection(int id) {
    if (equipmentIndex::findRecord(id) == nullptr) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    if (inspectionQueue::inQueue(id)) {
        cout << "Equipment " << id << " is already in the queue.\n";
        return;
    }
    inspectionQueue::enqueue(id);
}

void inspectNext() {
    if (inspectionQueue::isEmpty()) {
        cout << "No equipment waiting for inspection.\n";
        return;
    }
    int id = inspectionQueue::dequeue();
    equipment::node* record = equipmentIndex::findRecord(id);
    cout << "Inspecting:\n";
    equipment::printRecord(record);

    int c = 0;
    while (c < 1 || c > 3) {
        cout << "Result: 1. Good  2. Needs Repair  3. Damaged : ";
        c = readNumber();
    }
    inspectionHistory::result r;
    r.id = id;
    r.oldCondition = record->condition;
    if (c == 1) r.newCondition = "Good";
    if (c == 2) r.newCondition = "Needs Repair";
    if (c == 3) r.newCondition = "Damaged";

    record->condition = r.newCondition;
    inspectionHistory::push(r);
    cout << "Equipment " << id << " is now: " << r.newCondition << endl;
}

void undoLastInspection() {
    if (inspectionHistory::stackEmpty()) {
        cout << "Stack Underflow! Nothing to undo.\n";
        return;
    }
    inspectionHistory::result r = inspectionHistory::pop();
    equipment::node* record = equipmentIndex::findRecord(r.id);
    if (record == nullptr) {
        cout << "Equipment " << r.id << " was deleted. Nothing to undo.\n";
        return;
    }
    record->condition = r.oldCondition;
    cout << "Undo: Equipment " << r.id << " is back to: " << r.oldCondition << endl;
    if (!inspectionQueue::inQueue(r.id))
        inspectionQueue::enqueue(r.id);
}

void sortEquipmentByName() {
    equipment::sortLinkedList();
    // Sorting swaps record contents, so refresh the BST links by ID.
    for (equipment::node* record = equipment::firstRecord(); record != nullptr; record = record->next)
        equipmentIndex::linkRecord(record);
}

void needsAttention() {
    cout << "--- Needs Repair ---\n";
    if (equipment::showByCondition("Needs Repair") == 0)
        cout << "  none\n";
    cout << "--- Damaged ---\n";
    if (equipment::showByCondition("Damaged") == 0)
        cout << "  none\n";
}

void loadSampleData() {
    addEquipment(50, "Treadmill");
    addEquipment(30, "Football");
    addEquipment(70, "TennisRacket");
    addEquipment(20, "Basketball");
    addEquipment(40, "Dumbbell");
    addEquipment(60, "VolleyballNet");
    addEquipment(80, "RowingMachine");
}

} // namespace inspection
