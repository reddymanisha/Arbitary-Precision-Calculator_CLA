/**
 * @brief Deletes all nodes in a doubly linked list and frees memory.
 * 
 * This function iterates through the entire doubly linked list,
 * freeing each node's allocated memory. After deletion, the head
 * and tail pointers are set to NULL.
 * 
 * @param head Pointer to the head of the list
 * @param tail Pointer to the tail of the list
 * @return int SUCCESS on successful deletion, FAILURE if the list is already empty
 */
#include "apc.h"
#include <stdlib.h>

int delete_list(Dlist **head, Dlist **tail)
{
    if (*head == NULL)
        return FAILURE;  // List is already empty

    Dlist *temp = *head;

    /* Traverse the list and free each node */
    while (*head)
    {
        *head = temp->next;         // Move head to next node
        if (temp->next != NULL)
            (*head)->prev = NULL;   // Detach previous pointer
        free(temp);                 // Free current node
        temp = *head;               // Move to next node
    }

    /* Reset head and tail pointers */
    *head = NULL;
    *tail = NULL;

    return SUCCESS;
}
