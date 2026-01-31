/**
 * @brief Divides two numbers represented as doubly linked lists.
 * 
 * This function performs integer division of two large numbers stored
 * in doubly linked lists using repeated subtraction. The quotient is
 * stored in a new doubly linked list.
 * 
 * @param head1 Pointer to the head of the dividend's list
 * @param tail1 Pointer to the tail of the dividend's list
 * @param head2 Pointer to the head of the divisor's list
 * @param tail2 Pointer to the tail of the divisor's list
 * @param headR Pointer to the head of the result list (quotient)
 * @param tailR Pointer to the tail of the result list (quotient)
 * @return int SUCCESS on successful division
 */
#include "apc.h"
#include <stddef.h>

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, 
             Dlist **headR, Dlist **tailR)
{
    int count = 0; /* Stores the quotient */

    /* Special case: division by 1, quotient is the dividend itself */
    if(*head2 == *tail2 && (*head2)->data == 1)
    {
        *headR = NULL;
        *tailR = NULL;
        Dlist *tempHead1 = *head1;
        while(tempHead1)
        {
            insert_at_last(headR, tailR, tempHead1->data);
            tempHead1 = tempHead1->next;
        }
        return SUCCESS;
    }

    /* Compare dividend and divisor */
    int ret = compare_list(*head1, *tail1, *head2, *tail2);

    /* If dividend equals divisor, quotient is 1 */
    if(ret == EQUAL)
    {
        insert_at_first(headR, tailR, 1);
        return SUCCESS;
    }
    /* If dividend is smaller than divisor, quotient is 0 */
    else if(ret == SMALL)
    {
        insert_at_first(headR, tailR, 0);
        return SUCCESS;
    }

    /* Perform repeated subtraction until dividend < divisor */
    while(ret == LARGE || ret == EQUAL)
    {
        subtraction(head1, tail1, head2, tail2, headR, tailR);
        count++; /* Increment quotient */

        /* Update dividend with result of subtraction */
        delete_list(head1, tail1);
        *head1 = *headR;
        *tail1 = *tailR;
        *headR = NULL;
        *tailR = NULL;

        ret = compare_list(*head1, *tail1, *head2, *tail2);
    }

    /* Store the quotient in the result list */
    if(count == 0)
        insert_at_first(headR, tailR, 0);
    else
    {
        while(count)
        {
            insert_at_first(headR, tailR, count % 10);
            count = count / 10;
        }
    }

    return SUCCESS;
}
