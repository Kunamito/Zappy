/*
** EPITECH PROJECT, 2024
** include
** File description:
** linked lists
*/

#include <stdio.h>
#include <stdlib.h>
#include "linked_lists.h"

void ll_pop_back(void *list)
{
    ll_t **head = list;

    if (!*head) {
        return;
    }
    while ((*head)->next) {
        head = &((*head)->next);
    }
    free(*head);
    *head = NULL;
}
