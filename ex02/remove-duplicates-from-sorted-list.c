#include <stddef.h>

#ifndef STRUCT_LISTNODE
#define STRUCT_LISTNODE
typedef struct s_listnode
{
    int val;
    struct s_listnode* next;
} listnode;
#endif

listnode* remove_duplicates_from_sorted_list(listnode* param_1)
{
    listnode *curr;

    curr = param_1;
    while (curr != NULL && curr->next != NULL)
    {
        if (curr->val == curr->next->val)
        {
            curr->next = curr->next->next;
        }
        else
        {
            curr = curr->next;
        }
    }
    return (param_1);
}