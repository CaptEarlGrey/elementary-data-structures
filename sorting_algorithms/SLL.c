#include "SLL.h"
#include <stdlib.h>
#include <stdbool.h>

node* create_node(float val)
{
	node* newNode = (node*)malloc(sizeof(node));
	newNode->data = val;
	newNode->next = NULL;
	return newNode;
}

node* insert(node* current_head, float val) 
{
    node* newNode = create_node(val);
    newNode->next = current_head; 
    return newNode;
}


/**
 * @brief sorts a singly linked list using the Insertion Sort algorithm
 * @return the new head pointer of the sorted list
 */
node* list_insertion_sort(node* unsorted_list)
{
    // This will hold our brand new, sorted list as it's built
    node* sorted_list = NULL;

    // OUTER LOOP: Keep going until the original unsorted list is empty
    while (unsorted_list != NULL) {
        // 1. Pluck the head node off the unsorted list cleanly
        node* next_unsorted = unsorted_list->next; // Save the rest of the list
        node* target = unsorted_list;              // Isolate the current head
        unsorted_list = next_unsorted;             // Advance the main tracker

        // 2. CASE A: The sorted list is empty OR target is smaller than the current head.
        // It belongs at the absolute front!
        if (sorted_list == NULL || target->data <= sorted_list->data) {
            target->next = sorted_list;
            sorted_list = target;
        }
        // 3. CASE B: The target belongs somewhere in the middle or at the end.
        else {
            node* current = sorted_list;

            // Scan forward, checking current->next->data so we stop 
            // EXACTLY BEFORE the node that is bigger than our target.
            while (current->next != NULL && current->next->data < target->data) {
                current = current->next;
            }

            // Stitch the target directly between 'current' and 'current->next'
            target->next = current->next;
            current->next = target;
        }
    }

    // Return the new head of your beautifully sorted list
    return sorted_list;
}
