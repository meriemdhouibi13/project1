
# Project 1 Report: Linked List in C (Procedural Paradigm)

## Overview

This project implements a singly linked list library in C, demonstrating core procedural programming concepts through hands-on memory management and pointer-based data structure design.

---

## 1. Pointer Manipulation

Pointers are the backbone of the linked list. Each `Node` contains a `next` pointer that chains nodes together, and traversal works by following that chain:

```c
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Traversal
Node* current = list->head;
while (current != NULL) {
    current = current->next;
}
```

Member access through pointers uses the arrow operator (`node->data`), equivalent to `(*node).data`.

---

## 2. Dynamic Memory Allocation (malloc/free)

Nodes are allocated on the heap at runtime using `malloc()` and released with `free()`:

```c
Node* new_node = (Node*)malloc(sizeof(Node));
if (new_node == NULL) return 0; // always check for failure
```

Every `malloc()` is matched with a corresponding `free()` in removal and cleanup functions to prevent memory leaks. The `list_destroy()` function traverses the entire list and frees each node, saving the `next` pointer before freeing:

```c
Node* temp = current->next;
free(current);
current = temp;
```


## 3. Struct and Array Usage

Two structs define the data structure:

```c
typedef struct Node { int data; struct Node* next; } Node;
typedef struct { Node* head; int size; } LinkedList;
```

Structs group related data into logical units. The `Node` struct is self-referential (it contains a pointer to its own type), which is what makes the chain possible. The `LinkedList` struct holds metadata (`size`) alongside the head pointer for efficiency.


## 4. Pass-by-Value vs. Pass-by-Address

C is pass-by-value only, but passing a pointer simulates pass-by-reference. This project uses both patterns:

- **Pass-by-value**: Plain `int` parameters are copied; changes inside the function don't affect the caller.
- **Pass-by-address**: A pointer is passed so the function can modify the caller's variable directly. This is used for output parameters:

```c
int list_remove_front(LinkedList* list, int* out_value) {
    *out_value = list->head->data; // writes to the caller's variable
    ...
}

// Caller:
int removed;
list_remove_front(&list, &removed);
```

The `LinkedList*` parameter in nearly every function is also pass-by-address — without it, modifications to `head` or `size` wouldn't persist after the function returns.


## Conclusion

This implementation illustrates how procedural programming in C requires the programmer to explicitly manage memory, track ownership of heap-allocated data, and use pointers to share and mutate state across function boundaries — responsibilities that higher-level languages typically abstract away.

