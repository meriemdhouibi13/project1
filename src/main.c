

#include <stdio.h>
#include "../include/linked_list.h"

/*
 * Example 1: Basic Operations
 * Demonstrates list creation, insertion, and printing.
 */
void example_basic_operations(void) {
    printf("\n=== Example 1: Basic Operations ===\n");
    
    /* Create a linked list on the STACK
       This returns a LinkedList struct (pass-by-value semantics) */
    LinkedList list = list_create();
    printf("Created empty list\n");
    list_print(&list);
    
    /* Insert values at the front
       Pass-by-address: &list gives us a pointer to modify the list
       Pass-by-value: the integers are copied */
    printf("\nInserting at front: 10, 20, 30\n");
    list_insert_front(&list, 10);
    list_insert_front(&list, 20);
    list_insert_front(&list, 30);
    list_print(&list);
    printf("List size: %d\n", list_size(&list));
    
    /* Cleanup */
    list_destroy(&list);
    printf("List destroyed and memory freed\n");
}

/*
 * Example 2: Insertion at Different Positions
 * Demonstrates list_insert_end, list_insert_at, and pointer traversal.
 */
void example_insertion_variants(void) {
    printf("\n=== Example 2: Insertion Variants ===\n");
    
    LinkedList list = list_create();
    
    /* Insert at end */
    printf("Inserting at end: 100, 200, 300\n");
    list_insert_end(&list, 100);
    list_insert_end(&list, 200);
    list_insert_end(&list, 300);
    list_print(&list);
    
    /* Insert at specific positions
       This demonstrates index-based traversal via pointers */
    printf("\nInserting 150 at index 1\n");
    list_insert_at(&list, 1, 150);
    list_print(&list);
    
    printf("Inserting 350 at index 4 (end)\n");
    list_insert_at(&list, 4, 350);
    list_print(&list);
    
    list_destroy(&list);
}

/*
 * Example 3: Removal Operations
 * Demonstrates removal and use of pointer output parameters.
 */
void example_removal(void) {
    printf("\n=== Example 3: Removal Operations ===\n");
    
    LinkedList list = list_create();
    
    for (int i = 1; i <= 5; i++) {
        list_insert_end(&list, i * 10);
    }
    
    printf("Initial list:\n");
    list_print(&list);
    
    /* Remove from front using pointer output parameter
       This demonstrates pass-by-address for output:
       - &removed_value is a pointer to an int
       - The function stores the removed value there via *out_value */
    int removed_value;
    printf("\nRemoving from front:\n");
    list_remove_front(&list, &removed_value);
    printf("Removed value: %d\n", removed_value);
    list_print(&list);
    
    /* Remove from end */
    printf("\nRemoving from end:\n");
    list_remove_end(&list, &removed_value);
    printf("Removed value: %d\n", removed_value);
    list_print(&list);
    
    list_destroy(&list);
}

/*
 * Example 4: Access Operations
 * Demonstrates list_get with pointer output parameters.
 */
void example_access(void) {
    printf("\n=== Example 4: Access Operations ===\n");
    
    LinkedList list = list_create();
    
    printf("Building list: [5, 10, 15, 20, 25]\n");
    for (int i = 1; i <= 5; i++) {
        list_insert_end(&list, i * 5);
    }
    list_print(&list);
    
    /* Get values at specific indices
       This shows const correctness - list_get doesn't modify the list */
    printf("\nAccessing elements:\n");
    int value;
    for (int i = 0; i < list_size(&list); i++) {
        list_get(&list, i, &value);
        printf("Index %d: %d\n", i, value);
    }
    
    list_destroy(&list);
}

/*
 * Example 5: Complex Scenario
 * Demonstrates multiple operations and memory management integrity.
 */
void example_complex_scenario(void) {
    printf("\n=== Example 5: Complex Scenario ===\n");
    
    LinkedList list = list_create();
    int value;
    
    /* Build a list */
    printf("Building list with values 1-10:\n");
    for (int i = 1; i <= 10; i++) {
        list_insert_end(&list, i);
    }
    list_print(&list);
    
    /* Remove some elements from the middle (simulated via front and end) */
    printf("\nRemoving first two elements:\n");
    list_remove_front(&list, &value);
    list_remove_front(&list, &value);
    list_print(&list);
    
    /* Insert a new element */
    printf("\nInserting 99 at index 0:\n");
    list_insert_at(&list, 0, 99);
    list_print(&list);
    
    /* Remove from end multiple times */
    printf("\nRemoving last three elements:\n");
    for (int i = 0; i < 3; i++) {
        list_remove_end(&list, &value);
        printf("  Removed: %d\n", value);
    }
    list_print(&list);
    
    printf("Final list size: %d\n", list_size(&list));
    printf("Is empty? %s\n", list_is_empty(&list) ? "Yes" : "No");
    
    list_destroy(&list);
}

/*
 * Example 6: Demonstrating Stack vs Heap
 * Shows memory allocation patterns.
 */
void example_memory_demo(void) {
    printf("\n=== Example 6: Stack vs Heap Memory Visualization ===\n");
    
    printf("Stack allocation: LinkedList struct (fixed size)\n");
    LinkedList list = list_create();
    printf("  list.head = NULL (on stack)\n");
    printf("  list.size = 0 (on stack)\n");
    
    printf("\nHeap allocation: Node structs (dynamic)\n");
    printf("Inserting first value...\n");
    list_insert_front(&list, 42);
    printf("  malloc() called for Node (on heap)\n");
    printf("  new_node->data = 42\n");
    printf("  new_node->next = NULL\n");
    printf("  list.head now points to this heap node\n");
    
    list_print(&list);
    
    printf("\nInserting second value...\n");
    list_insert_front(&list, 100);
    printf("  malloc() called for another Node (on heap)\n");
    printf("  new_node->next = previous head (pointer manipulation)\n");
    printf("  list.head updated to point to new node\n");
    
    list_print(&list);
    
    printf("\nDestructing list...\n");
    list_destroy(&list);
    printf("  free() called for each node\n");
    printf("  All heap memory returned to system\n");
    printf("  list.head = NULL\n");
}

/* Main function - demonstrates all examples */
int main(void) {
    printf("╔════════════════════════════════════════════════════════╗\n");
    printf("║  Linked List Library - Procedural Programming Examples ║\n");
    printf("║  Demonstrating: Pointers, malloc/free, Structs, etc.   ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n");
    
    example_basic_operations();
    example_insertion_variants();
    example_removal();
    example_access();
    example_complex_scenario();
    example_memory_demo();
    
    printf("\n╔════════════════════════════════════════════════════════╗\n");
    printf("║         All examples completed successfully!           ║\n");
    printf("║  Check the report for detailed explanation of concepts ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n");
    
    return 0;
}
