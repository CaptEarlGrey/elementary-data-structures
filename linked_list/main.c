#include <stdio.h>
#include "linked_list.h"

int main() {
    printf("===================================\n");
    printf("TESTING CIRCULAR DOUBLY LINKED LIST\n");
    printf("===================================\n\n");

    // 1. Initialize the list with its sentinel node
    node* list = init_sentinel();
    printf("Initial list state:\n");
    print(list);
    printf("\n");

    // 2. Test Inserting at the Head (Front)
    // Passing the sentinel directly inserts right after it (the front)
    printf("--- Inserting 10, then 20 at the front ---\n");
    insert(list, 10);
    insert(list, 20);
    print(list);
    printf("\n");

    // 3. Test Inserting at the Tail (Back)
    // list->prev always points to the last node. Passing it inserts at the very end!
    printf("--- Inserting 30, then 40 at the back ---\n");
    insert(list->prev, 30);
    insert(list->prev, 40);
    print(list);
    printf("\n");

    // 4. Test Reversing the List
    printf("--- Reversing the list ---\n");
    reverse(list);
    print(list);
    printf("\n");

    // 5. Test Searching for an Element
    printf("--- Searching for element 30 ---\n");
    node* found = search(list, 30);
    if (found != NULL) {
        printf("Found node with value: %d\n", found->data);
    }
    else {
        printf("Element not found.\n");
    }
    printf("\n");

    // 6. Test Deleting an Element
    printf("--- Deleting element 30 ---\n");
    delete_node(found);
    print(list);
    printf("\n");

    // 7. Test Deleting remaining items until empty
    printf("--- Emptying the list ---\n");
    while (list->next != list) {
        delete_node(list->next); // Keep deleting the first real element
    }
    print(list);

    // Clean up the sentinel node itself before exiting
    delete_node(list);

    printf("===============================\n");
    printf("All linked list tests complete!\n");
    printf("===============================\n");

    return 0;
}
