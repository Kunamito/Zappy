/*
** EPITECH PROJECT, 2024
** vector
** File description:
** init vector
*/

#include <stddef.h>
#include <stdlib.h>
#include "vector.h"

void *init_vector_length(size_t size, size_t length)
{
    vector_t *vect = calloc(sizeof(vector_t) + (size * length), 1);

    if (vect == NULL)
        return NULL;
    vect->capacity = length;
    vect->stored = 0;
    vect->size = size;
    return (void *)(vect + 1);
}


void *init_vector(size_t size)
{
    return init_vector_length(size, INIT_SIZE);
}
