#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdlib.h>
#include <stdio.h>

/*
 * Node structure: represents a single element in the linked list.
 * This demonstrates struct usage - combining data and metadata (pointer).
 * 
 * data: stores an integer value
 * next: pointer to the next node (NULL if last node)
 */
typedef struct Node {
    int data;
    struct Node* next;
} Node;

/*
 * LinkedList structure: represents the entire linked list.
 * Maintains a head pointer to track the first node.
 * 
 * head: pointer to the first node in the list
 * size: tracks the number of elements (optional, for efficiency)
 */
typedef struct {
    Node* head;
    int size;
} LinkedList;

/* ===== Function Declarations ===== */

/*
 * list_create()
 * 
 * Purpose: Create and initialize an empty linked list.
 * Pass-by-value is implicit here (returns a new struct by value).
 * 
 * Returns: A new LinkedList struct with head=NULL and size=0
 * Demonstrates: Stack allocation and struct initialization
 */
LinkedList list_create(void);

/*
 * list_insert_front()
 * 
 * Purpose: Insert a value at the front of the list.
 * Pass-by-address (pointer) is used to modify the list.
 * 
 * Parameters:
 *   list: pointer to LinkedList (pass-by-address to modify)
 *   value: the integer to insert (pass-by-value)
 * 
 * Returns: 1 on success, 0 on allocation failure
 * Demonstrates: malloc, pointer manipulation, struct field access via pointer (->)
 */
int list_insert_front(LinkedList* list, int value);

/*
 * list_insert_end()
 * 
 * Purpose: Insert a value at the end of the list.
 * Pass-by-address is used to maintain list consistency.
 * 
 * Parameters:
 *   list: pointer to LinkedList (pass-by-address)
 *   value: the integer to insert (pass-by-value)
 * 
 * Returns: 1 on success, 0 on allocation failure
 * Demonstrates: Traversal, pointer arithmetic, dynamic allocation
 */
int list_insert_end(LinkedList* list, int value);

/*
 * list_insert_at()
 * 
 * Purpose: Insert a value at a specific index (0-based).
 * Pass-by-address with index arithmetic.
 * 
 * Parameters:
 *   list: pointer to LinkedList
 *   index: position where the value should be inserted (0 = front)
 *   value: the integer to insert
 * 
 * Returns: 1 on success, 0 on failure (invalid index or allocation failure)
 * Demonstrates: Pointer traversal, index-based access
 */
int list_insert_at(LinkedList* list, int index, int value);

/*
 * list_remove_front()
 * 
 * Purpose: Remove and return the first element from the list.
 * Pass-by-address to modify the list, pass-by-address output parameter for value.
 * 
 * Parameters:
 *   list: pointer to LinkedList (modified in-place)
 *   out_value: pointer to int where the removed value is stored
 * 
 * Returns: 1 if removal succeeded, 0 if list was empty
 * Demonstrates: free() to deallocate, pointer parameter as output
 */
int list_remove_front(LinkedList* list, int* out_value);

/*
 * list_remove_end()
 * 
 * Purpose: Remove and return the last element from the list.
 * 
 * Parameters:
 *   list: pointer to LinkedList
 *   out_value: pointer to int where the removed value is stored
 * 
 * Returns: 1 on success, 0 if list was empty
 */
int list_remove_end(LinkedList* list, int* out_value);

/*
 * list_get()
 * 
 * Purpose: Retrieve (without removing) the value at a specific index.
 * 
 * Parameters:
 *   list: pointer to LinkedList (const, not modified)
 *   index: position of element (0-based)
 *   out_value: pointer to int where the value is stored
 * 
 * Returns: 1 on success, 0 if index out of bounds
 * Demonstrates: Const usage, traversal, pointer parameter as output
 */

int list_get(const LinkedList* list, int index, int* out_value);

/*
 * list_size()
 * 
 * Purpose: Return the number of elements in the list.
 * Pass-by-value (const pointer) - only reading, no modification.
 * 
 * Parameters:
 *   list: pointer to LinkedList (const)
 * 
 * Returns: The number of elements in the list
 */
int list_size(const LinkedList* list);

/*
 * list_is_empty()
 * 
 * Purpose: Check if the list is empty.
 * 
 * Parameters:
 *   list: pointer to LinkedList (const)
 * 
 * Returns: 1 if empty, 0 if not empty
 */
int list_is_empty(const LinkedList* list);

/*
 * list_print()
 * 
 * Purpose: Print all elements in the list to stdout.
 * Demonstrates: Traversal and const correctness.
 * 
 * Parameters:
 *   list: pointer to LinkedList (const)
 */
void list_print(const LinkedList* list);
/*
 * list_destroy()
 * 
 * Purpose: Free all dynamically allocated memory and clear the list.
 * Pass-by-address to completely reset the list.
 * 
 * Parameters:
 *   list: pointer to LinkedList (will be reset to empty state)
 * 
 * Demonstrates: free() usage, proper cleanup, preventing memory leaks
 */
void list_destroy(LinkedList* list);

#endif /* LINKED_LIST_H */
