#pragma once

namespace equipment {

struct node;

} // namespace equipment

namespace equipmentIndex {

void addRecord(equipment::node* record);
void linkRecord(equipment::node* record);
void removeRecord(int id);
equipment::node* findRecord(int id);
bool isEmpty();
void showTraversals();

} // namespace equipmentIndex
