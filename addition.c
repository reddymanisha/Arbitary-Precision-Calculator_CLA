/**
 * @brief Performs addition of two large integers using doubly linked lists.
 *
 * This function adds two numbers represented as doubly linked lists.
 * It handles both same-sign and different-sign cases:
 *  - If both signs are the same, normal addition is performed.
 *  - If signs differ, subtraction is performed based on magnitude
 *    comparison and the sign of the larger number is preserved.
 *
 * Each node of the linked list stores a single digit.
 *
 * @param head1 Double pointer to the head of the first number list
 * @param tail1 Double pointer to the tail of the first number list
 * @param head2 Double pointer to the head of the second number list
 * @param tail2 Double pointer to the tail of the second number list
 * @param headR Double pointer to the head of the result list
 * @param tailR Double pointer to the tail of the result list
 * @param sign1 Pointer to the sign character of the first number ('+' or '-')
 * @param sign2 Pointer to the sign character of the second number ('+' or '-')
 *
 * @return SUCCESS if the addition operation completes successfully
 *
 * @note
 * - Each node stores exactly one digit (0–9)
 * - compare_list() is used to determine the larger magnitude
 * - subtraction() assumes first number ≥ second number in magnitude
 */
#include "apc.h"
#include <stddef.h>

int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR,
             char *sign1, char *sign2)
{
    Dlist *tempTail1 = *tail1;
    Dlist *tempTail2 = *tail2;

    int carry = 0;
    int num = 0;

    char orig_sign1 = *sign1;
    char orig_sign2 = *sign2;
    char resultSign;

    /* Case 1: Both numbers have the same sign */
    if (*sign1 == *sign2)
    {
        resultSign = *sign1;

        while (tempTail1 || tempTail2)
        {
            int digit1 = tempTail1 ? tempTail1->data : 0;
            int digit2 = tempTail2 ? tempTail2->data : 0;

            if (tempTail1)
                tempTail1 = tempTail1->prev;
            if (tempTail2)
                tempTail2 = tempTail2->prev;

            num = digit1 + digit2 + carry;
            carry = num / 10;

            insert_at_first(headR, tailR, num % 10);
        }

        if (carry)
            insert_at_first(headR, tailR, carry);

        /* Remove leading zeros */
        while (*headR && *headR != *tailR && (*headR)->data == 0)
            remove_leading_zeros(headR, tailR);
    }
    /* Case 2: Numbers have different signs */
    else
    {
        int ret = compare_list(*head1, *tail1, *head2, *tail2);

        /* Convert to positive for magnitude subtraction */
        *sign1 = '+';
        *sign2 = '+';

        if (ret == LARGE)
        {
            subtraction(head1, tail1, head2, tail2, headR, tailR);
            resultSign = orig_sign1;
        }
        else if (ret == SMALL)
        {
            subtraction(head2, tail2, head1, tail1, headR, tailR);
            resultSign = orig_sign2;
        }
        else
        {
            insert_at_first(headR, tailR, 0);
            resultSign = '+';
        }
    }

    /* Apply result sign */
    if (*headR && resultSign == '-')
        (*headR)->data *= -1;

    return SUCCESS;
}
