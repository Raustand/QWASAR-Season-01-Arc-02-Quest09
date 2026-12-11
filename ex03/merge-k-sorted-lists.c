#include <stddef.h>

#ifndef STRUCT_LISTNODE
#define STRUCT_LISTNODE
typedef struct s_listnode
{
    int val;
    struct s_listnode* next;
} listnode;
#endif

#ifndef STRUCT_LISTNODE_ARRAY
#define STRUCT_LISTNODE_ARRAY
typedef struct s_listnode_array
{
    int size;
    listnode **array;
} listnode_array;
#endif

static listnode *merge_two_lists(listnode *l1, listnode *l2)
{
    listnode dummy;
    listnode *tail;

    dummy.val = 0;
    dummy.next = NULL;
    tail = &dummy;
    while (l1 != NULL && l2 != NULL)
    {
        if (l1->val <= l2->val)
        {
            tail->next = l1;
            l1 = l1->next;
        }
        else
        {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }
    if (l1 != NULL)
    {
        tail->next = l1;
    }
    else
    {
        tail->next = l2;
    }
    return (dummy.next);
}

listnode* merge_k_sorted_lists(listnode_array* param_1)
{
    int count;
    int i;

    if (param_1 == NULL || param_1->size <= 0 || param_1->array == NULL)
    {
        return (NULL);
    }
    count = param_1->size;
    while (count > 1)
    {
        i = 0;
        while (i < count / 2)
        {
            param_1->array[i] = merge_two_lists(
                param_1->array[i],
                param_1->array[count - 1 - i]
            );
            i++;
        }
        count = (count + 1) / 2;
    }
    return (param_1->array[0]);
}