# Study Guide – Project 140 (read before the discussion)

> The guidelines say every member may be asked about **their own part AND the whole design**.
> The data structure implementations in `Source_Code/` follow the lab algorithms. See the suggested split below for the files to review.

---

## 1. The project in one sentence
A sports facility stores its equipment, sends items to be inspected **in arrival order (Queue)**, saves each
inspection result **(Stack)** so the last one can be undone, and finds any item fast by its **ID (BST)**.
All records are kept in a **Linked List**.

## 2. The 4 structures

| Structure | What it stores in our project | Why this structure | Functions (same as lab) |
|---|---|---|---|
| **Linked List** (Lab 5) | Every equipment record: `id`, `name`, `condition`, `next` | Number of items is unknown; nodes are created only when needed; delete without shifting | `insertatend`, `deletenode`, `searchlist`, `printList`, `sortLinkedList`, `listsize` |
| **BST** (Lab 6) | `data` = equipment ID + `record` = pointer to that equipment in the list | Search by ID is O(log n) on average instead of O(n); finds duplicates; inorder gives sorted IDs | `insert`, `search`, `delNode`, `getSuccessor`, `inorderTraversal`, `preorderTraversal`, `postorderTraversal` |
| **Queue** (Lab 3) | IDs of equipment waiting for inspection | Fair: first sent = first inspected (**FIFO**) | `enqueue`, `dequeue`, `peek`, `isEmpty`, `isFull`, `size`, `display` |
| **Stack** (Lab 2) | Inspection results `{id, oldCondition, newCondition}` | The newest result is seen/undone first (**LIFO**) | `push`, `pop`, `stackEmpty`, `stackFull`, `stackSize`, `displayStack` |

**LIFO vs FIFO (sure question)**
- Stack – **L**ast **I**n **F**irst **O**ut – pile of plates. Undo cancels the **latest** inspection.
- Queue – **F**irst **I**n **F**irst **O**ut – line at a shop. The **first** item sent is inspected first.

## 3. How the structures work together
```
Add (1)        -> insertatend() in Linked List  -> insert() in BST (ID + pointer to the list node)
Send (7)       -> search() in BST (must exist)  -> enqueue() in Queue
Inspect (8)    -> dequeue() from Queue -> search() in BST -> change condition in the list node
                  -> push() {id, old, new} on the Stack
Undo (11)      -> pop() from Stack -> search() in BST -> put old condition back -> enqueue() again
Delete (2)     -> refused if the ID is in the Queue; else delNode() in BST, then deletenode() in list
Sort (14)      -> sortLinkedList() swaps node data -> then BST pointers are updated
```
**Consistency rules (the professor asks about this – R9):**
1. Each record is stored **once** (in the list). The BST only has a **pointer** to it.
2. Every add goes into **both** the list and the BST (`addEquipment`).
3. Update changes the **name only** – the ID (BST key) never changes, so the BST stays correct.
4. You can't delete an item that is waiting in the queue.
5. Delete from the BST **first**, then the list (the BST points to the list node).
6. After sorting, data moves between list nodes, so we loop over the list and fix each BST `record` pointer.

## 4. Two scenarios beyond basic add/delete (required)
1. **Inspection workflow**: queue → inspect → result on stack → "needs attention" report (15).
2. **Undo**: pop the last result, restore the old condition, put the item back in the queue.

## 5. Code explanations you must know

**Stack (Lab 2)** – array `stackArr[100]`, `top = -1` means empty.
`push`: `top++; stackArr[top] = value;` · `pop`: return `stackArr[top]`, then `top--` · full when `top == capacity - 1` · size = `top + 1`.
(We called the array `stackArr` because the name `stack` clashes with C++'s built-in `std::stack`.)

**Queue (Lab 3)** – array `queueArr[5]`, `front = rear = -1` means empty.
`enqueue`: if `front == -1` set `front = 0`; `rear++`; store. · `dequeue`: take `queueArr[front]`, `front++`;
if `front > rear` → reset both to -1. · full when `rear == queueSize - 1` · size = `rear - front + 1`.
*Limitation:* this is a simple (linear) queue – space at the start is reused only when the queue becomes empty.
A **circular queue** (`rear = (rear + 1) % n`, Lab 3 Example 2) would fix that.

**Linked List (Lab 5)** – `insertatend`: create node with `new`, walk to the last node, link it.
`deletenode(key)`: if head has the key → `head = temp->next`; else walk with `prev` and `temp`, then
`prev->next = temp->next`. We use `new`/`delete` instead of `malloc` because the node has `string` fields.

**BST (Lab 6)** – smaller IDs go left, bigger go right.
- `insert`: if root is null → `new Node`; else go left or right (recursion).
- `search` (recursion): null → not found; equal → found; bigger → right; smaller → left.
- `delNode` – 3 cases: **leaf**, **one child** (return the child), **two children** (copy the inorder successor = smallest in the right subtree, then delete the successor).
- Duplicates: `addEquipment` calls `search` first; if found → "Duplicate ID!".

Sample data tree:
```
            50
       30        70
    20    40   60    80
Inorder   (Left-Root-Right): 20 30 40 50 60 70 80   <- always sorted
Preorder  (Root-Left-Right): 50 30 20 40 70 60 80
Postorder (Left-Right-Root): 20 40 30 60 80 70 50
```

**Sort (Lab 5 sort)** – `current` starts at head; `index` walks the nodes after it; if
`current->name > index->name` swap their data. Two nested loops → O(n²).
**Search** – by ID uses the BST (fast); by name uses linear search on the list (`searchlist`) because the name is not the BST key.

**Names** are read with `cin >> name`, so a name is one word (e.g. `TennisRacket`).

**Input check** – `readNumber()`: if the user types letters, `cin` fails → `cin.clear()` + `cin.ignore()` and ask again. The program never crashes.

## 6. Big-O (n = number of equipment)
| Operation | Big-O | Why |
|---|---|---|
| push / pop / peek (stack) | O(1) | only `top` changes |
| enqueue / dequeue / peek (queue) | O(1) | only `front`/`rear` change |
| inQueue / display queue | O(q) | loop over waiting items (q ≤ 5) |
| insertatend, deletenode, searchlist, printList | O(n) | walk the list |
| BST insert / search / delNode | O(log n) average, **O(n) worst** | worst when IDs are added in order (1,2,3…) → tree becomes a line |
| BST traversals | O(n) | every node once |
| sortLinkedList | O(n²) | two nested loops |

## 7. Limitations (say at least one)
- BST is not balanced → worst case O(n). (AVL tree would fix it.)
- Queue is a simple array of 5; free space at the front is reused only after the queue empties (circular queue would fix it).
- Data is lost when the program closes (no file).
- Name search is exact (case-sensitive).

## 8. Likely questions – short answers
1. **Why a linked list?** The number of items is unknown and add/delete needs no shifting.
2. **Why a BST if we have the list?** Search by ID: O(log n) average instead of O(n).
3. **Why does the BST store a pointer?** So the data is stored once and an update is seen everywhere.
4. **Enqueue when full?** "Queue is Full (Overflow)", nothing added.
5. **Pop when empty?** "Stack Underflow! Nothing to undo."
6. **Worst case of BST search?** O(n), when keys are inserted in sorted order.
7. **Which traversal is sorted?** Inorder.
8. **Where are duplicate IDs handled?** `addEquipment` → `equipmentIndex::findRecord(id)` before inserting.
9. **What does `getSuccessor` do?** Goes right once, then left as far as possible = smallest key in the right subtree.
10. **Why delete from BST before the list?** The BST node points to the list node.

## 9. Suggested split
| Member | Part |
|---|---|
| 1 | Linked List in `EquipmentList.cpp/.h` |
| 2 | BST in `EquipmentIndex.cpp/.h` |
| 3 | Queue in `InspectionQueue.cpp/.h` and the send/inspect workflow in `InspectionSystem.cpp` |
| 4 | Stack in `InspectionHistory.cpp/.h` and undo in `InspectionSystem.cpp` |
| 5 | Sort in `EquipmentList.cpp`, BST link refresh in `InspectionSystem.cpp`, Big-O, and report |
| 6 | Menu in `main.cpp`, `readNumber` in `InspectionSystem.cpp`, testing, and screenshots |
