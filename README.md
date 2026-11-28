# CS212 – Project 140: Sports Equipment Inspection System

A menu-driven C++ console program, written in the same style as the CS212 labs.
The source under `Source_Code/` is split by responsibility. No STL containers are used (no `std::stack`, `std::queue`, `std::list`, `std::map`).

| Structure | Role (from the project list) | Lab it follows |
|---|---|---|
| **Linked List** | Equipment condition records (ID, name, condition) | Lab 5 (`struct node`, `head`, `insertatend`, `deletenode`, `searchlist`, `printList`, `sortLinkedList`) |
| **BST** | Equipment lookup by ID (each node also points to the record in the list) | Lab 6 (`struct Node`, `insert`, `search`, `delNode`, `getSuccessor`, traversals) |
| **Queue** (array, size 5) | Equipment awaiting inspection – FIFO | Lab 3 Example 1 (`queueArr`, `front`, `rear`, `enqueue`, `dequeue`, `peek`, `isEmpty`, `isFull`, `size`, `display`) |
| **Stack** (array, size 100) | Recent inspection results – LIFO, used for undo | Lab 2 (`top = -1`, `n = 100`, `push`, `pop`, `isEmpty`, `isFull`, `size`, `display`) |
| **Sort** | Sort equipment by name | Lab 5 sort (`current` / `index` swap) |

## Folder layout
```
CS212_Project140_Sports_Equipment_Inspection/
  README.md          <- this file
  Source_Code/       <- menu, inspection workflow, and data structures
  Report/            <- project report (.docx and .pdf)
  Screenshots/       <- put your labeled screenshots here
  Tests/             <- test cases
  Study_Guide.md     <- for the team: how to explain everything in the discussion
```

## Source files

| Files | Responsibility |
|---|---|
| `main.cpp` | Menu and command dispatch |
| `InspectionSystem.cpp/.h` | Equipment and inspection workflows that use multiple structures |
| `EquipmentList.cpp/.h` | Equipment records, name search, and sorting |
| `EquipmentIndex.cpp/.h` | BST lookup by equipment ID and traversals |
| `InspectionQueue.cpp/.h` | FIFO queue for pending inspections |
| `InspectionHistory.cpp/.h` | LIFO history for displaying and undoing inspections |

## Build and run

From the repository root, with a C++17 compiler:

```sh
g++ -std=c++17 -Wall Source_Code/EquipmentIndex.cpp Source_Code/EquipmentList.cpp Source_Code/InspectionHistory.cpp Source_Code/InspectionQueue.cpp Source_Code/InspectionSystem.cpp Source_Code/main.cpp -o inspection
```

Run `./inspection` on Linux/macOS or `.\inspection.exe` in Windows PowerShell.

- **VS Code** — Open the repository folder and run the **Run project** task. It builds the program first.
- **Visual Studio** — Create an empty C++ project, add all six `.cpp` files from `Source_Code/` as existing items, and build with C++17 or newer. Use **Ctrl + F5** to run.

## 2-minute demo
1. `17` load sample data → `6` display all.
2. `7` send **30**, `7` send **70** → `9` queue shows `30 70` (FIFO).
3. `8` inspect → `2` Needs Repair (30 comes out first). `8` again → `3` Damaged (70).
4. `12` history: 70 on top (LIFO). `10` peek. `15` needs attention.
5. `11` undo → 70 back to "Not Inspected" and back in the queue.
6. `13` BST traversals, `14` sort by name, `16` sizes, `18` exit.
