#ifndef APC_H
#define APC_H

/*----------------------------*/
/*          MACROS            */
/*----------------------------*/

#define SUCCESS 0   /* Operation successful */
#define FAILURE -1  /* Operation failed */

#define LARGE 3     /* Used in compare_list: first number is larger */
#define SMALL 2     /* Used in compare_list: first number is smaller */
#define EQUAL 1     /* Used in compare_list: numbers are equal */


/*----------------------------*/
/*       DATA STRUCTURES      */
/*----------------------------*/

/**
 * @brief Doubly linked list node structure
 * 
 * Each node stores a single digit of a number.
 * The list allows traversal in both directions.
 */
typedef struct node
{
    struct node *prev;  /* Pointer to previous node */
    int data;           /* Single digit of the number */
    struct node *next;  /* Pointer to next node */
} Dlist;


/*----------------------------*/
/*       EXTERNAL VARIABLES   */
/*----------------------------*/

extern char sign1;  /* Sign of the first operand: '+' or '-' */
extern char sign2;  /* Sign of the second operand: '+' or '-' */


/*----------------------------*/
/*       FUNCTION PROTOTYPES  */
/*----------------------------*/

/**
 * @brief Converts command-line number arguments to doubly linked lists.
 */
int digit_to_list(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
                  char *argv[], char *sign1, char *sign2);

/**
 * @brief Adds two numbers represented as doubly linked lists.
 */
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR, char *sign1, char *sign2);

/**
 * @brief Subtracts the second number from the first, using doubly linked lists.
 */
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR);

/**
 * @brief Multiplies two numbers represented as doubly linked lists.
 */
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR);

/**
 * @brief Divides the first number by the second, using doubly linked lists.
 */
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR);

/**
 * @brief Inserts a digit at the end of the linked list.
 *        Used to store operands as digits in DLL from command-line arguments.
 */
int insert_at_last(Dlist **head, Dlist **tail, int data);

/**
 * @brief Inserts a digit at the beginning of the linked list.
 *        Used to store results as digits in DLL.
 */
int insert_at_first(Dlist **head, Dlist **tail, int data);

/**
 * @brief Prints the digits stored in a doubly linked list.
 */
void print_list(Dlist *head);

/**
 * @brief Swaps two doubly linked lists (used for subtraction when first < second).
 */
void swap_list(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);

/**
 * @brief Removes leading zeros from a doubly linked list (except the last digit).
 */
void remove_leading_zeros(Dlist **headR, Dlist **tailR);

/**
 * @brief Compares the numeric value of two lists.
 * 
 * @return int Returns LARGE, SMALL, or EQUAL
 */
int compare_data(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2);

/**
 * @brief Compares two numbers represented as doubly linked lists.
 */
int compare_list(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2);

/**
 * @brief Deletes all nodes in a doubly linked list.
 */
int delete_list(Dlist **head, Dlist **tail);

/**
 * @brief Converts a string operand into a doubly linked list of digits and sets its sign.
 */
void process_operand(Dlist **head, Dlist **tail, char *str, char *sign);

/**
 * @brief Frees all nodes in a doubly linked list.
 */
void free_lists(Dlist **head, Dlist **tail);

#endif /* APC_H */
