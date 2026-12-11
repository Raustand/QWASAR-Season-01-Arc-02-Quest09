# Welcome to Quest09
***

## Task
What is the problem? And where is the challenge?

The objective of **Quest09** is to implement four singly linked list algorithms in 
C (`ex00` through `ex03`) focusing on in-place pointer manipulation, one-pass two-pointer 
traversal, duplicate elimination, and divide-and-conquer list merging:

```

- **ex00 (`reverse_linked_list`):** Reverse a singly linked list in-place by re-linking `next` 
pointers without allocating new nodes or swapping values, returning the new head.

- **ex01 (`remove_nth_node_from_end_of_list`):** Remove the $n$-th node from the end of a singly 
linked list in a single pass and return its head, cleanly handling edge cases such as removing the head node itself.

- **ex02 (`remove_duplicates_from_sorted_list`):** Given a sorted singly linked list, unlink all 
duplicate nodes so that each distinct value appears only once while keeping the list sorted.

- **ex03 (`merge_k_sorted_lists`):** Merge an array of $k$ sorted singly linked lists (`listnode_array*`) 
into a single sorted linked list and return its head, along with an analysis of its time and space complexity.

```

The main challenges include preventing dangling pointers or losing references to the remainder of the 
list while rewiring `next` pointers in-place, handling head-node removal cleanly without branching errors, 
avoiding premature pointer advancement across runs of consecutive duplicates, and merging $k$ sorted lists 
efficiently without degrading into $O(N \cdot k)$ sequential passes.

## Description
How have you solved the problem?

Each exercise is implemented inside its designated directory (`ex00/` to `ex03/`) as a standalone C 
source file with `#ifndef` header guards around `listnode` and `listnode_array` struct definitions 
and without a `main()` entry point:

```

1. **In-Place List Reversal (`ex00`):** Used a three-pointer sliding window (`prev`, `curr`, and `next_node`) 
to save `curr->next`, point `curr->next` backward to `prev`, and advance through the list in $O(n)$ time and $O(1)$ 
auxiliary space.

2. **One-Pass $n$-th Node Removal (`ex01`):** Anchored a stack-allocated sentinel `dummy` node before `param_1` and 
maintained a fixed gap of $n + 1$ steps between `fast` and `slow` pointers so `slow` lands directly on the predecessor 
of the target node—allowing uniform unlinking even when the head node is removed.

3. **Sorted Duplicate Removal (`ex02`):** Traversed the list with a single `curr` pointer, bypassing `curr->next` 
whenever `curr->val == curr->next->val` and advancing `curr` only when the next node holds a strictly distinct value.

4. **Divide-and-Conquer $k$-Way Merge (`ex03`):** Implemented an iterative `merge_two_lists` helper using a sentinel 
`dummy` tail pointer and paired lists from opposite ends of `param_1->array` (`i` and `count - 1 - i`) 
across $\lceil \log_2 k \rceil$ rounds:

   - **Time Complexity:** $O(N \log k)$, where $N$ is the total number of nodes across all $k$ lists. 
   Each merge round processes all $N$ nodes linearly, and halving the active list count each round completes 
   in $\lceil \log_2 k \rceil$ passes (improving over $O(N \cdot k)$ sequential merging).

   - **Space Complexity:** $O(1)$ auxiliary space, as all pointer splicing is performed iteratively in-place 
   without recursion call stacks or dynamic memory allocation.

```

## Installation
How to install your project? npm install? make? make re?

This repository contains standalone C library functions rather than a compiled executable, so no `npm install` or `make` 
build step is required. Compile any exercise alongside your own `main.c` test file using `gcc`:

```bash
gcc -Wall -Wextra -Werror main.c ex00/reverse-linked-list.c -o test_reverse

```

## Usage
How does it work?

Include the listnode (and listnode_array for ex03) struct definitions and function prototypes in 
a main.c file, link it with the desired exercise file, and run the compiled binary:

```
#include <stdio.h>

#ifndef STRUCT_LISTNODE
#define STRUCT_LISTNODE
typedef struct s_listnode
{
    int val;
    struct s_listnode* next;
} listnode;
#endif

listnode* reverse_linked_list(listnode* param_1);
listnode* remove_duplicates_from_sorted_list(listnode* param_1);

int main(void)
{
    listnode n3 = {2, NULL};
    listnode n2 = {1, &n3};
    listnode n1 = {1, &n2};

    listnode *dedup = remove_duplicates_from_sorted_list(&n1);
    listnode *rev = reverse_linked_list(dedup);

    while (rev != NULL)
    {
        printf("%d -> ", rev->val); // Output: 2 -> 1 -> NULL
        rev = rev->next;
    }
    printf("NULL\n");
    return (0);
}


```


Compile and execute:

```Bash
gcc -Wall -Wextra -Werror main.c ex00/reverse-linked-list.c ex02/remove-duplicates-from-sorted-list.c -o my_project
./my_project

```

### The Core Team

Tessoh Tchinda Raustand (raustand_t)

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
