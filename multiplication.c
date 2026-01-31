/**
 * @brief Multiplies two numbers represented as doubly linked lists.
 * 
 * This function performs multiplication of two large numbers stored
 * in doubly linked lists digit by digit. It handles zero operands 
 * and uses the standard long multiplication approach.
 * 
 * @param head1 Pointer to the head of the first operand's list
 * @param tail1 Pointer to the tail of the first operand's list
 * @param head2 Pointer to the head of the second operand's list
 * @param tail2 Pointer to the tail of the second operand's list
 * @param headR Pointer to the head of the result list
 * @param tailR Pointer to the tail of the result list
 * @return int SUCCESS on successful multiplication
 */

#include "apc.h"
#include <stddef.h>

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, 
                   Dlist **headR, Dlist **tailR)
{
    /* Temporary result lists for intermediate multiplication results */
    Dlist *headR1 = NULL, *tailR1 = NULL;
    Dlist *headR2 = NULL, *tailR2 = NULL;

    /* Pointers to iterate from the tail (least significant digit) */
    Dlist *tempTail1 = *tail1;
    Dlist *tempTail2 = *tail2;

    int carry = 0;       /* Carry for single digit multiplication */
    int zeroCount = 0;   /* Used to shift intermediate results by multiplying with 10^i */
    int num = 0;         /* Stores intermediate multiplication value of two digits */

    /* If either number is 0, the result is 0 */
    if ((*head1 == *tail1  && (*head1)->data == 0) || 
        (*head2 == *tail2 &&  (*head2)->data == 0))
    {
        insert_at_first(headR, tailR, 0);
        return SUCCESS;
    }

    /* Iterate over each digit of the second operand from least to most significant */
    while(tempTail2)
    {
        carry = 0;
        headR2 = NULL;
        tailR2 = NULL;

        /* Add zeros at the end to account for place value (10^zeroCount) */
        for(int i = 0; i < zeroCount; i++)
            insert_at_first(&headR2, &tailR2, 0);

        tempTail1 = *tail1;

        /* Multiply current digit of second operand with all digits of first operand */
        while(tempTail1)
        {
            num = tempTail1->data * tempTail2->data + carry;
            carry = num / 10;  /* Carry for next digit */

            /* If this is the last digit of tempTail2, store in headR1 as final intermediate result */
            if(tempTail2->next == NULL)
                insert_at_first(&headR1, &tailR1, num % 10);

            /* Always store in temporary result headR2 */
            insert_at_first(&headR2, &tailR2, num % 10);

            tempTail1 = tempTail1->prev;
        }

        /* If carry remains after finishing one column multiplication */
        if(tempTail2->next == NULL && carry)
            insert_at_first(&headR1, &tailR1, carry);
        else if(carry)
            insert_at_first(&headR2, &tailR2, carry);

        /* Add intermediate result to running total */
        if(tempTail2->next != NULL)
        {
            char plus = '+';
            addition(&headR1, &tailR1, &headR2, &tailR2, headR, tailR, &plus, &plus);

            /* Delete old intermediate lists to avoid memory leak */
            delete_list(&headR1, &tailR1);
            delete_list(&headR2, &tailR2);

            /* Update headR1 and tailR1 to point to new total */
            headR1 = *headR;
            tailR1 = *tailR;
            *tailR = NULL;
            *headR = NULL;
        }

        tempTail2 = tempTail2->prev;
        zeroCount++; /* Increase shift for next column */
    }

    /* Set final result pointers */
    *headR = headR1;
    *tailR = tailR1;

    return SUCCESS;
}
