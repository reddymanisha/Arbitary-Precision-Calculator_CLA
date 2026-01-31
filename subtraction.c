/**
 * @brief Performs subtraction of two large integers using doubly linked lists.
 *
 * This function subtracts the second number from the first number
 * (Number1 − Number2). Each number is represented as a doubly linked
 * list where each node stores a single digit. The subtraction is
 * performed digit-by-digit starting from the least significant digit
 * while handling borrow propagation.
 *
 * @param head1 Double pointer to the head of the first number list
 * @param tail1 Double pointer to the tail of the first number list
 * @param head2 Double pointer to the head of the second number list
 * @param tail2 Double pointer to the tail of the second number list
 * @param headR Double pointer to the head of the result list
 * @param tailR Double pointer to the tail of the result list
 *
 * @return SUCCESS if the subtraction is completed successfully
 *
 * @note Assumptions:
 * - Absolute value of Number1 is greater than or equal to Number2
 * - Each node contains a single digit (0–9)
 */

#include "apc.h"
#include <stddef.h>

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    int num = 0;        /* Result digit */
    int borrow = 0;     /* Borrow flag */
    int digit1 = 0;     /* Digit from first number */
    int digit2 = 0;     /* Digit from second number */

    /* Temporary pointers starting from LSB (tail) */
    Dlist *tempTail1 = *tail1;
    Dlist *tempTail2 = *tail2;

    /* Loop until all digits are processed */
    while (tempTail1 || tempTail2)
    {
        /* Fetch digits, use 0 if list is exhausted */
        digit1 = tempTail1 ? tempTail1->data : 0;
        digit2 = tempTail2 ? tempTail2->data : 0;

        /* Apply previous borrow */
        digit1 = digit1 - borrow;

        /* If borrow is needed */
        if (digit1 < digit2)
        {
            digit1 += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        /* Perform subtraction for current digit */
        num = digit1 - digit2;

        /* Insert result digit at the front (MSB side) */
        insert_at_first(headR, tailR, num);

        /* Move to next significant digit */
        if (tempTail1)
            tempTail1 = tempTail1->prev;

        if (tempTail2)
            tempTail2 = tempTail2->prev;
    }

    /* Remove leading zeros from the result */
    while (*headR && *headR != *tailR && (*headR)->data == 0)
    {
        remove_leading_zeros(headR, tailR);
    }

    return SUCCESS;
}
