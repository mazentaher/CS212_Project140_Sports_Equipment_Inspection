#pragma once

#include <string>

namespace inspection {

int readNumber();
void addEquipment(int id, std::string name);
void deleteEquipment(int id);
void updateEquipment(int id);
void findById(int id);
void sendForInspection(int id);
void inspectNext();
void undoLastInspection();
void sortEquipmentByName();
void needsAttention();
void loadSampleData();

} // namespace inspection
