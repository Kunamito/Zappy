/*
** EPITECH PROJECT, 2024
** linked_lists
** File description:
** test_init
*/

#include <criterion/assert.h>
#include <criterion/criterion.h>
#include <criterion/internal/assert.h>
#include <criterion/internal/test.h>
#include <stdio.h>
#include <stdlib.h>
#include "header.h"
#include "linked_lists.h"

Test(simple_push_back, linked_lists)
{
    test_struct_t *head = NULL;
    test_struct_t *new = calloc(1, sizeof(test_struct_t));

    new->data = 1;
    ll_push_back(&head, new);
    cr_assert_eq(head->data, 1);
}

Test(simple_push_front, linked_lists)
{
    test_struct_t *head = NULL;
    test_struct_t *new = calloc(1, sizeof(test_struct_t));

    new->data = 1;
    ll_push_front(&head, new);
    cr_assert_eq(head->data, 1);
}

Test(simple_pop_back, linked_lists)
{
    test_struct_t *head = NULL;
    test_struct_t *new = calloc(1, sizeof(test_struct_t));

    new->data = 1;
    ll_push_back(&head, new);
    ll_pop_back(&head);
    cr_assert_eq(head, NULL);
}

Test(simple_pop_front, linked_lists)
{
    test_struct_t *head = NULL;
    test_struct_t *new = calloc(1, sizeof(test_struct_t));

    new->data = 1;
    ll_push_back(&head, new);
    ll_pop_front(&head);
    cr_assert_eq(head, NULL);
}
