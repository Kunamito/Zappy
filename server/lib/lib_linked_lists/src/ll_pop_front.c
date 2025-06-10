/*
** EPITECH PROJECT, 2024
** include
** File description:
** linked lists
*/

#include <stdlib.h>
#include "linked_lists.h"

void ll_pop_front(void *list)
{
    ll_t **head = list;
    ll_t *next = (*head)->next;

    free(*head);
    *head = next;
}
