/*
** EPITECH PROJECT, 2024
** include
** File description:
** linked lists
*/

#include "linked_lists.h"

size_t ll_size(void *list)
{
    ll_t *head = list;
    size_t nb = 0;

    while (head) {
        nb++;
        head = head->next;
    }
    return nb;
}
