/*
** EPITECH PROJECT, 2024
** include
** File description:
** linked lists
*/

#include <stdlib.h>
#include "linked_lists.h"

void ll_free(void *list, void (*f)(void *))
{
    ll_t *head = list;

    if (!head) {
        return;
    }
    ll_free(head->next, f);
    if (f) {
        f(head);
    }
    free(head);
}
