/*
** EPITECH PROJECT, 2024
** include
** File description:
** linked lists
*/

#ifndef LINKED_LISTS_H
    #define LINKED_LISTS_H

    #include <stdbool.h>
    #include <stddef.h>
    #include <stdarg.h>
    #include <unistd.h>

typedef struct ll_s {
    struct ll_s *next;
}ll_t;

void ll_push_front(void *list, void *to_push);
void ll_push_back(void *list, void *to_push);
void ll_pop_front(void *list);
void ll_pop_back(void *list);
size_t ll_size(void *list);

void ll_free(void *list, void (*f)(void *));

#endif
