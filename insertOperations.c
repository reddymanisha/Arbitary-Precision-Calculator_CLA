#include "apc.h"
#include <stdlib.h>

/**
 * @brief Inserts a new node at the beginning of a doubly linked list.
 * 
 * This function creates a new node with the given data and inserts it
 * at the front of the doubly linked list. Used primarily for building
 * the result list in arithmetic operations.
 * 
 * @param head Pointer to the head of the list
 * @param tail Pointer to the tail of the list
 * @param data Integer data to insert
 * @return int SUCCESS on successful insertion, FAILURE on memory allocation failure
 */
int insert_at_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (!new)
        return FAILURE;  // Memory allocation failed

    new->prev = NULL;
    new->data = data;
    new->next = NULL;

    /* If list is empty, new node is both head and tail */
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    /* Insert at beginning */
    (*head)->prev = new;
    new->next = *head;
    *head = new;

    return SUCCESS;
}

/**
 * @brief Inserts a new node at the end of a doubly linked list.
 * 
 * This function creates a new node with the given data and inserts it
 * at the end of the doubly linked list. Used primarily for storing 
 * operands from the command line input.
 * 
 * @param head Pointer to the head of the list
 * @param tail Pointer to the tail of the list
 * @param data Integer data to insert
 * @return int SUCCESS on successful insertion, FAILURE on memory allocation failure
 */
int insert_at_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (!new)
        return FAILURE;  // Memory allocation failed

    new->prev = NULL;
    new->data = data;
    new->next = NULL;

    /* If list is empty, new node is both head and tail */
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    /* Insert at end */
    (*tail)->next = new;
    new->prev = *tail;
    *tail = new;

    return SUCCESS;
}