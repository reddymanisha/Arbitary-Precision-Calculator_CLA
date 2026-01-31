#include "apc.h"
#include <stddef.h>
#include <stdlib.h>

int compare_list(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2)
{
    int listOneNodes = 0;
    int listTwoNodes = 0;

    Dlist *t1 = head1;
	Dlist *t2 = head2;

    while(t1)
    {
        listOneNodes++;
        t1 = t1 -> next;
    }

    while(t2)
    {
        listTwoNodes++;
        t2 = t2 -> next;
    }

    if(listOneNodes > listTwoNodes)
        return LARGE;
    else if(listOneNodes < listTwoNodes)
        return SMALL;
    else
        return compare_data(head1, tail1, head2, tail2);
}

int compare_data(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2)
{
    Dlist *t1 = head1;
	Dlist *t2 = head2;

    while(t1 && t2)
    {
        if(t1 -> data > t2 -> data)
            return LARGE;
        else if(t1 -> data < t2 -> data)
            return SMALL;

        t1 = t1 -> next;
        t2 = t2 -> next;
    }

    return EQUAL;
}

void remove_leading_zeros(Dlist **headR, Dlist **tailR)
{
	Dlist *tempR = *headR;

	*headR = tempR -> next;
	free(tempR);
	tempR = *headR;

	if(*headR != NULL)
		(*headR) -> prev = NULL;

}

void swap_list(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
	Dlist *temphead = *head1;
	Dlist *temptail = *tail1;

	*head1 = *head2;
	*tail1 = *tail2;
	*head2 = temphead;
	*tail2 = temptail;
}