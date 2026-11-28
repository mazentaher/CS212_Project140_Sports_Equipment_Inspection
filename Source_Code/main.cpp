#include "EquipmentIndex.h"
#include "EquipmentList.h"
#include "InspectionHistory.h"
#include "InspectionQueue.h"
#include "InspectionSystem.h"

#include <iostream>

using std::cin;
using std::cout;
using std::endl;
using std::string;

int main() {
    int choice, id;
    string name;

    do {
        cout << "\n===== Sports Equipment Inspection System =====\n";
        cout << "1.  Add equipment\n";
        cout << "2.  Delete equipment\n";
        cout << "3.  Update equipment name\n";
        cout << "4.  Find equipment by ID (BST)\n";
        cout << "5.  Find equipment by name (linear search)\n";
        cout << "6.  Display all equipment (linked list)\n";
        cout << "7.  Send equipment for inspection (enqueue)\n";
        cout << "8.  Inspect next equipment (dequeue + push)\n";
        cout << "9.  Display inspection queue\n";
        cout << "10. Show last inspection result (peek)\n";
        cout << "11. Undo last inspection (pop)\n";
        cout << "12. Display inspection history (stack)\n";
        cout << "13. BST traversals (inorder / preorder / postorder)\n";
        cout << "14. Sort equipment by name\n";
        cout << "15. Equipment needing attention\n";
        cout << "16. Sizes of all structures\n";
        cout << "17. Load sample data\n";
        cout << "18. Exit\n";
        cout << "Enter your choice: ";
        choice = inspection::readNumber();

        switch (choice) {
        case 1:
            cout << "Enter ID: ";
            id = inspection::readNumber();
            cout << "Enter name: ";
            cin >> name;
            inspection::addEquipment(id, name);
            break;
        case 2:
            cout << "Enter ID to delete: ";
            id = inspection::readNumber();
            inspection::deleteEquipment(id);
            break;
        case 3:
            cout << "Enter ID to update: ";
            id = inspection::readNumber();
            inspection::updateEquipment(id);
            break;
        case 4:
            cout << "Enter ID: ";
            id = inspection::readNumber();
            inspection::findById(id);
            break;
        case 5:
            cout << "Enter name: ";
            cin >> name;
            if (equipment::searchlist(name) == 0)
                cout << "Element is not present in the list.\n";
            break;
        case 6:
            equipment::printList();
            break;
        case 7:
            cout << "Enter ID to send for inspection: ";
            id = inspection::readNumber();
            inspection::sendForInspection(id);
            break;
        case 8:
            inspection::inspectNext();
            break;
        case 9:
            inspectionQueue::display();
            break;
        case 10:
            inspectionHistory::showLastResult();
            break;
        case 11:
            inspection::undoLastInspection();
            break;
        case 12:
            inspectionHistory::displayStack();
            break;
        case 13:
            equipmentIndex::showTraversals();
            break;
        case 14:
            inspection::sortEquipmentByName();
            equipment::printList();
            break;
        case 15:
            inspection::needsAttention();
            break;
        case 16:
            cout << "Linked List : " << equipment::listsize() << " equipment\n";
            cout << "Queue       : " << inspectionQueue::size() << " / " << inspectionQueue::queueSize << " waiting";
            if (inspectionQueue::isFull()) cout << " (FULL)";
            if (!inspectionQueue::isEmpty()) cout << " | next: " << inspectionQueue::peek();
            cout << endl;
            cout << "Stack       : " << inspectionHistory::stackSize() << " results\n";
            if (equipmentIndex::isEmpty())
                cout << "BST         : empty\n";
            else
                cout << "BST         : not empty\n";
            break;
        case 17:
            inspection::loadSampleData();
            break;
        case 18:
            cout << "Exiting program...\n";
            break;
        default:
            cout << "Invalid Choice! Please try again.\n";
        }
    } while (choice != 18);

    return 0;
}
