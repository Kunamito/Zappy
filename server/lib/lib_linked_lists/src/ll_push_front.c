/*
** EPITECH PROJECT, 2024
** include
** File description:
** linked lists
*/

#include "linked_lists.h"

void ll_push_front(void *list, void *to_push)
{
    ll_t **head = list;

    ((ll_t *)to_push)->next = *head;
    *head = to_push;
}
