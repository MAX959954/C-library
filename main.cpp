#include <iostream>
#include "linkedlist.h"
#include "stack.h"
#include "hashmap.h"
#include "queue.h"
#include "doubleLinkedList.h"
#include "BST.h"

int main () {

    LinkedList* list = listCreate();

    listPushBack(list , 10);
    listPushFront(list , 20);
    listRemove(list , 5);

    std::cout << "contains 20" << listContains(list , 20) << "\n";

    listPrint(list);

    listRemove (list , 10);
    listPrint(list);
    listDestroy(list);

    // STACK -----

    Stack* stack = initialize(4);
    push(stack , 10);
    push(stack , 20);
    std::cout << "peek: " << peek(stack) << "\n";

    stack_print(stack);

    destroy(stack);

    // HASH_MAP -----

    HashMap* map = hashmap_create(4);

    hashmap_put(map, "apple", 10);
    hashmap_put(map, "banana", 20);
    hashmap_put(map, "cherry", 30);
    hashmap_put(map, "apple", 99);

    hashmap_print(map); // порядок не гарантирован - это нормально для хэш-таблицы

    int value;
    if (hashmap_get(map, "banana", &value)) {
        std::cout << "banana = " << value << "\n";
    }

    std::cout << "contains \"cherry\"? " << hashmap_contains(map, "cherry") << "\n";

    hashmap_remove(map, "banana");
    std::cout << "contains \"banana\" after remove? " << hashmap_contains(map, "banana") << "\n";

    // провоцируем resize вставкой большого числа ключей
    for (int i = 0; i < 20; i++) {
        std::string key = "key" + std::to_string(i);
        hashmap_put(map, key.c_str(), i);
    }
    std::cout << "size after 20 inserts: " << map->size << "\n";

    hashmap_destroy(map);

    // queue 

    Queue* q = queue_create(4);

    queue_enqueue(q, 10);
    queue_enqueue(q, 20);
    queue_enqueue(q, 30);
    queue_print(q);   // front -> [10, 20, 30] <- back

    std::cout << "dequeue: " << queue_dequeue(q) << "\n"; // 10
    std::cout << "dequeue: " << queue_dequeue(q) << "\n"; // 20
    queue_print(q);   // front -> [30] <- back   (head is now at index 2, not 0)

    // теперь enqueue снова - tail "оборачивается" обратно к началу массива,
    // используя освободившиеся слоты 0 и 1
    queue_enqueue(q, 40);
    queue_enqueue(q, 50);
    queue_enqueue(q, 60);   // capacity=4 уже занята -> вызовет queue_grow
    queue_print(q);   // front -> [30, 40, 50, 60] <- back

    queue_destroy(q);

    //double linked list
    DList* dlist = dlist_create();

    dlist_push_back(dlist, 10);
    dlist_push_back(dlist, 20);
    dlist_push_front(dlist, 5);

    dlist_print_forward(dlist);    // head -> [5 <-> 10 <-> 20] <- tail
    dlist_print_backward(dlist);   // tail -> [20 <-> 10 <-> 5] <- head

    dlist_remove(dlist, 10);
    dlist_print_forward(dlist);    // head -> [5 <-> 20] <- tail

    dlist_destroy(dlist);


    //// BST -----

    BST* tree = create_bst();

    bst_insert(tree, 50);
    bst_insert(tree, 30);
    bst_insert(tree, 70);
    bst_insert(tree, 20);
    bst_insert(tree, 40);
    bst_insert(tree, 60);
    bst_insert(tree, 80);
    bst_insert(tree, 50); // duplicate, should be ignored

    std::cout << "size: " << tree->size << "\n";
    std::cout << "height: " << height(tree) << "\n";

    print_inorder_bst(tree);     // sorted order: 20 30 40 50 60 70 80
    print_leveloder_bst(tree);   // 50 30 70 20 40 60 80

    std::cout << "contains 40? " << bst_contains(tree, 40) << "\n";
    std::cout << "contains 99? " << bst_contains(tree, 99) << "\n";

    bst_remove(tree, 30);        // node with two children -> successor logic
    print_inorder_bst(tree);     // 20 40 50 60 70 80

    bst_remove(tree, 80);        // leaf node
    print_inorder_bst(tree);     // 20 40 50 60 70

    std::cout << "size after removes: " << tree->size << "\n";

    bst_destroy(tree);
    
    return 0;
}