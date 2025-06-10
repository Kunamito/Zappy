/*
** EPITECH PROJECT, 2024
** include
** File description:
** linked lists
*/

#include "linked_lists.h"

void ll_push_back(void *list, void *to_push)
{
    ll_t **head = list;

    while (*head)
        head = &(*head)->next;
    *head = (ll_t *)to_push;
}
