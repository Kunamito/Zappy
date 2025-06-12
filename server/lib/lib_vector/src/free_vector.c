/*
** EPITECH PROJECT, 2024
** vector
** File description:
** free vector
*/

#include <stdlib.h>
#include "vector.h"

void free_vector(void *vector, void (*func)(void *))
{
    vector_t *vect = NULL;

    if (!vector) {
        return;
    }
    vect = get_vector_struct(vector);
    if (func) {
        for (size_t i = 0; i < vect->stored; i++) {
            func(vector);
            vector += vect->size;
        }
    }
    free(vect);
}
