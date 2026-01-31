#include "apc.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/**
 * @brief Converts command-line number arguments to doubly linked lists.
 * 
 * This function extracts the two operands from argv[] and converts each 
 * into a linked list of digits. The sign of each number is also stored separately.
 * 
 * @param head1 Pointer to the head of the first operand's linked list
 * @param tail1 Pointer to the tail of the first operand's linked list
 * @param head2 Pointer to the head of the second operand's linked list
 * @param tail2 Pointer to the tail of the second operand's linked list
 * @param argv Command-line arguments
 * @param sign1 Pointer to store the sign of the first operand ('+' or '-')
 * @param sign2 Pointer to store the sign of the second operand ('+' or '-')
 * @return int Returns SUCCESS on successful conversion
 */
int digit_to_list(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, char *argv[], char *sign1, char *sign2)
{
    process_operand(head1, tail1, argv[1], sign1);
    process_operand(head2, tail2, argv[3], sign2);

    return SUCCESS;
}


/**
 * @brief Converts a string representing a number into a linked list of digits.
 * 
 * This function processes each character of the operand string:
 * - Detects and stores the sign.
 * - Ignores leading zeros.
 * - Inserts digits into a doubly linked list.
 * - Validates that each character is a digit.
 * 
 * @param head Pointer to the head of the linked list for this operand
 * @param tail Pointer to the tail of the linked list for this operand
 * @param str The operand string (e.g., "-12345")
 * @param sign Pointer to store the sign of the operand ('+' or '-')
 */
void process_operand(Dlist **head, Dlist **tail, char *str, char *sign)
{
    // Determine sign
    *sign = (str[0] == '-') ? '-' : '+';

    // Start index after optional '+' or '-'
    int j = (str[0] == '+' || str[0] == '-') ? 1 : 0;
    int digit;
    bool first_non_zero_seen = false;

    // Check for invalid input: only '+' or '-' without digits
    if ((str[0] == '+' || str[0] == '-') && str[1] == '\0')
    {
        printf("Invalid Operand!!\n");
        exit(FAILURE);
    }

    // Process each character
    while (str[j])
    {
        if (str[j] >= '0' && str[j] <= '9') // Valid digit
        {
            digit = str[j] - '0';

            // Skip leading zeros
            if (digit != 0)
            {
                first_non_zero_seen = true;
                insert_at_last(head, tail, digit);
            }
            else if (first_non_zero_seen) // Include zeros after first non-zero
            {
                insert_at_last(head, tail, digit);
            }
        }
        else // Invalid character
        {
            printf("Error: Invalid operand detected.\n"
                   "Please enter a valid integer using digits only, optionally starting with '+' or '-' for the sign.\n"
                   "Example: 123, -456, +789\n");
            exit(FAILURE);
        }
        j++;
    }

    // If no digits were inserted (input was "0" or invalid), insert 0
    if (*head == NULL || *tail == NULL)
    {
        *sign = '+';
        insert_at_last(head, tail, 0);
    }
}
