/*
 * linked_list.c
 * 
 * Implementation of a singly linked list in C.
 * This file demonstrates all procedural paradigm concepts:
 *  - Pointer manipulation and arithmetic
 *  - Dynamic memory management (malloc/free)
 *  - Struct usage
 *  - Pass-by-address vs. pass-by-value
 *  - Stack vs. Heap dynamics
 *
 * Author: Procedural Programming Example
 * Date: April 2026
 */

#include "../include/linked_list.h"

/* ===== Helper Functions ===== */

/*
 * _create_node()
 * 
 * Private helper function to create a new node.
 * This function demonstrates dynamic memory allocation on the heap.
 * 
 * Parameters:
 *   data: the integer value to store in the node
 * 
 * Returns: Pointer to the newly allocated Node, or NULL if malloc fails
 * 
 * MEMORY MANAGEMENT:
 *   - malloc() allocates memory on the HEAP
 *   - The caller is responsible for eventually freeing this memory
 *   - Demonstrates pass-by-value (data is copied, not referenced)
 */
static Node* _create_node(int data) {
    /* Allocate memory for a new Node on the heap */
    Node* new_node = (Node*)malloc(sizeof(Node));
    
    if (new_node == NULL) {
        /* malloc failed - memory exhausted */
        fprintf(stderr, "Error: Memory allocation failed in _create_node()\n");
        return NULL;
    }
    
    /* Initialize the node data */
    new_node->data = data;      /* Store the passed-by-value data */
    new_node->next = NULL;      /* Initialize next pointer to NULL */
    
    return new_node;            /* Return pointer to heap-allocated memory */
}

/*
 * _find_node_at()
 * 
 * Private helper to find the node at a given index without removing it.
 * Demonstrates pointer traversal and pass-by-address usage.
 * 
 * Parameters:
 *   list: pointer to LinkedList (const, not modified)
 *   index: 0-based position to find
 * 
 * Returns: Pointer to the node at index, or NULL if index out of bounds
 */
static Node* _find_node_at(const LinkedList* list, int index) {
    if (index < 0 || index >= list->size) {
        return NULL;
    }
    
    Node* current = list->head;
    
    /* Traverse the list by following pointers */
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    
    return current;
}

/* ===== Public Functions ===== */

LinkedList list_create(void) {
    /*
     * Create a LinkedList struct on the STACK.
     * This is pass-by-value semantics - the struct is copied when returned.
     * The head pointer is initialized to NULL (no nodes allocated yet).
     */
    LinkedList list;
    list.head = NULL;
    list.size = 0;
    
    return list;
}

int list_insert_front(LinkedList* list, int value) {
    /*
     * POINTER MANIPULATION DEMONSTRATION:
     *  - list is pass-by-address (pointer)
     *  - value is pass-by-value (copied)
     *  - We modify the list structure through the pointer
     */
    
    /* Create a new node on the heap */
    Node* new_node = _create_node(value);
    if (new_node == NULL) {
        return 0;  /* Allocation failed */
    }
    
    /* Link the new node to the current front */
    /* This demonstrates pointer manipulation:
       - new_node->next is a pointer field
       - We store the old head (could be NULL) in it
       - list->head dereferences the list pointer and accesses the head field */
    new_node->next = list->head;
    
    /* Make the new node the front of the list */
    list->head = new_node;
    list->size++;
    
    return 1;  /* Success */
}

int list_insert_end(LinkedList* list, int value) {
    /*
     * Insert at the end requires traversing the list.
     * Demonstrates linked list traversal via pointer arithmetic.
     */
    
    Node* new_node = _create_node(value);
    if (new_node == NULL) {
        return 0;
    }
    
    /* Special case: empty list */
    if (list->head == NULL) {
        list->head = new_node;
        list->size++;
        return 1;
    }
    
    /* Traverse to the last node (where next == NULL)
       This shows pointer traversal - following the chain of next pointers */
    Node* current = list->head;
    while (current->next != NULL) {
        /* Move to the next node by dereferencing the next pointer */
        current = current->next;
    }
    
    /* Link the last node to the new node */
    current->next = new_node;
    list->size++;
    
    return 1;
}

int list_insert_at(LinkedList* list, int index, int value) {
    /*
     * Insert at specific index.
     * This combines multiple pointer manipulation techniques.
     */
    
    if (index < 0 || index > list->size) {
        fprintf(stderr, "Error: Index %d out of bounds\n", index);
        return 0;
    }
    
    /* Special case: insert at front */
    if (index == 0) {
        return list_insert_front(list, value);
    }
    
    /* Find the node before the insertion point */
    Node* current = _find_node_at(list, index - 1);
    if (current == NULL) {
        return 0;
    }
    
    Node* new_node = _create_node(value);
    if (new_node == NULL) {
        return 0;
    }
    
    /* Insert the new node between current and current->next
       This demonstrates pointer manipulation:
       1. new_node->next = current->next (chain the rest of the list)
       2. current->next = new_node (insert new node)
    */
    new_node->next = current->next;
    current->next = new_node;
    list->size++;
    
    return 1;
}

int list_remove_front(LinkedList* list, int* out_value) {
    /*
     * Remove from front.
     * Demonstrates:
     *  - Checking NULL pointers
     *  - Using pointer as output parameter (out_value)
     *  - Calling free() to deallocate heap memory
     */
    
    if (list->head == NULL) {
        fprintf(stderr, "Error: Cannot remove from empty list\n");
        return 0;
    }
    
    Node* temp = list->head;
    
    /* Store the value being removed in the output parameter
       This shows pass-by-address used for output:
       - out_value is a pointer to int
       - *out_value dereferences it to store the value */
    *out_value = temp->data;
    
    /* Advance the head pointer to the next node */
    list->head = temp->next;
    
    /* Free the memory that was allocated for the node
       This is critical - without this, memory leaks occur.
       The memory was allocated on the heap with malloc(),
       so it must be explicitly freed with free(). */
    free(temp);
    temp = NULL;  /* Good practice: set to NULL after freeing */
    
    list->size--;
    
    return 1;
}

int list_remove_end(LinkedList* list, int* out_value) {
    /*
     * Remove from end.
     * More complex than remove_front because we need to find the second-to-last node.
     */
    
    if (list->head == NULL) {
        fprintf(stderr, "Error: Cannot remove from empty list\n");
        return 0;
    }
    
    /* Special case: only one node */
    if (list->head->next == NULL) {
        *out_value = list->head->data;
        free(list->head);
        list->head = NULL;
        list->size--;
        return 1;
    }
    
    /* Find the second-to-last node */
    Node* current = list->head;
    while (current->next->next != NULL) {
        current = current->next;
    }
    
    /* current->next is now the last node */
    Node* temp = current->next;
    *out_value = temp->data;
    
    /* Disconnect the last node */
    current->next = NULL;
    
    /* Free the last node's memory */
    free(temp);
    temp = NULL;
    
    list->size--;
    
    return 1;
}

int list_get(const LinkedList* list, int index, int* out_value) {
    /*
     * Get value at index without removing.
     * Demonstrates const correctness and pointer output parameters.
     */
    
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "Error: Index %d out of bounds\n", index);
        return 0;
    }
    
    Node* node = _find_node_at(list, index);
    if (node == NULL) {
        return 0;
    }
    
    *out_value = node->data;
    return 1;
}

int list_size(const LinkedList* list) {
    /*
     * Return the size.
     * This function is const - it doesn't modify the list.
     * The pointer is const, so the compiler enforces that list->head cannot be changed.
     */
    return list->size;
}

int list_is_empty(const LinkedList* list) {
    /*
     * Check if empty.
     * Demonstrates NULL pointer checking.
     */
    return list->head == NULL;
}

void list_print(const LinkedList* list) {
    /*
     * Print all elements in order.
     * Demonstrates list traversal from a const pointer.
     */
    
    if (list->head == NULL) {
        printf("List: []\n");
        return;
    }
    
    printf("List: [");
    
    Node* current = list->head;
    while (current != NULL) {
        printf("%d", current->data);
        
        if (current->next != NULL) {
            printf(" -> ");
        }
        
        current = current->next;
    }
    
    printf("]\n");
}

void list_destroy(LinkedList* list) {
    /*
     * Free all memory and reset the list.
     * This demonstrates proper cleanup and memory deallocation.
     * 
     * CRITICAL: This function must be called before the program ends
     * to avoid memory leaks. Every node allocated with malloc() must be freed.
     */
    
    Node* current = list->head;
    
    /* Traverse the entire list, freeing each node */
    while (current != NULL) {
        /* Store pointer to next node before freeing current */
        Node* temp = current->next;
        
        /* Free the memory for the current node */
        free(current);
        current = NULL;
        
        /* Move to the next node */
        current = temp;
    }
    
    /* Reset the list structure */
    list->head = NULL;
    list->size = 0;
}
