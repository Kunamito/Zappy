/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** main
*/

#include <stdio.h>
#include "vector.h"

int main(void)
{
    char *vec = init_vector(sizeof(char));

    char c = 'a';
    push_back_vector(vec, &c);
    printf("%c\n", vec[0]);
}
