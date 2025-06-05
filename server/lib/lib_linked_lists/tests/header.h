/*
** EPITECH PROJECT, 2024
** vector
** File description:
** header
*/

#ifndef TEST_H
    #define TEST_H

    #define CONST_A(a) ((char const *const *const)(a))

typedef struct test_struct_s {
    struct test_struct_s *next;
    int data;
}test_struct_t;

void redirect_all_stdout(void);
void assert_char_arrays(char **actual, char **expected);

#endif
