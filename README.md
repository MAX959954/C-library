# C-library

A small collection of classic data structures implemented in C, with a `main.cpp` driver that exercises each one.

## Data structures

| Structure | Header | Backing |
|---|---|---|
| Singly linked list | [linkedList.h](linkedList.h) | node-based |
| Doubly linked list | [doubleLinkedList.h](doubleLinkedList.h) | node-based |
| Stack | [stack.h](stack.h) | dynamic array |
| Queue | [queue.h](queue.h) | circular dynamic array |
| Hash map | [hashmap.h](hashmap.h) | chaining (buckets of linked entries) |
| Binary search tree | [BST.h](BST.h) | node-based |

All structures store `int` values (the hash map additionally keys on a `const char*` string).

## Building

Requires a C/C++ compiler (e.g. g++/gcc from MinGW). From the project root:

```sh
g++ main.cpp linkedList.c doubleLinkedList.c stack.c queue.c hashmap.c BST.c -o main.exe
./main.exe
```

Each `.c` file implements one data structure and can be compiled/used independently of `main.cpp` by including its matching header.

## Usage

Each structure follows the same pattern: `*_create` to allocate, a handful of operations, `*_destroy` to free everything.

### Linked list

```c
#include "linkedList.h"

LinkedList* list = listCreate();
listPushBack(list, 10);
listPushFront(list, 20);
listRemove(list, 10);
listContains(list, 20);   // 1
listPrint(list);          // [20]
listDestroy(list);
```

### Doubly linked list

```c
#include "doubleLinkedList.h"

DList* dlist = dlist_create();
dlist_push_back(dlist, 10);
dlist_push_front(dlist, 5);
dlist_remove(dlist, 10);
dlist_print_forward(dlist);   // head -> [5] <- tail
dlist_print_backward(dlist);
dlist_destroy(dlist);
```

### Stack

```c
#include "stack.h"

Stack* stack = initialize(4);   // initial capacity
push(stack, 10);
push(stack, 20);
peek(stack);                    // 20
pop(stack);
destroy(stack);
```

### Queue

```c
#include "queue.h"

Queue* q = queue_create(4);     // initial capacity
queue_enqueue(q, 10);
queue_enqueue(q, 20);
queue_dequeue(q);                // 10
queue_print(q);                  // front -> [20] <- back
queue_destroy(q);
```

### Hash map

```c
#include "hashmap.h"

HashMap* map = hashmap_create(4);
hashmap_put(map, "apple", 10);

int value;
if (hashmap_get(map, "apple", &value)) {
    // value == 10
}

hashmap_contains(map, "apple");  // 1
hashmap_remove(map, "apple");
hashmap_destroy(map);
```

### Binary search tree

```c
#include "BST.h"

BST* tree = create_bst();
bst_insert(tree, 50);
bst_insert(tree, 30);
bst_insert(tree, 70);

bst_contains(tree, 30);       // 1
bst_remove(tree, 30);

print_inorder_bst(tree);      // sorted values
print_leveloder_bst(tree);    // breadth-first
height(tree);

bst_destroy(tree);
```

## Notes

- These are learning implementations, not optimized for production use (e.g. the BST is unbalanced, so worst-case operations are O(n)).
- Ownership is manual: every `*_create` must be paired with a matching `*_destroy` to avoid leaks.
