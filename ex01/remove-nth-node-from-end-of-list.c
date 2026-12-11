#include <stddef.h>

#ifndef STRUCT_LISTNODE
#define STRUCT_LISTNODE
typedef struct s_listnode
{
    int val;
    struct s_listnode* next;
} listnode;
#endif

listnode* remove_nth_node_from_end_of_list(listnode* param_1, int param_2)
{
    listnode dummy;
    listnode *fast;
    listnode *slow;
    int i;

    if (param_1 == NULL || param_2 <= 0)
    {
        return (param_1);
    }
    dummy.val = 0;
    dummy.next = param_1;
    fast = &dummy;
    slow = &dummy;
    i = 0;
    while (i <= param_2 && fast != NULL)
    {
        fast = fast->next;
        i++;
    }
    while (fast != NULL)
    {
        fast = fast->next;
        slow = slow->next;
    }
    if (slow->next != NULL)
    {
        slow->next = slow->next->next;
    }
    return (dummy.next);
}