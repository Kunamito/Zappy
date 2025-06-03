/*
** EPITECH PROJECT, 2024
** vector
** File description:
** pop_back
*/

#include <stddef.h>
#include <string.h>
#include "vector.h"

void popback_vector(void *vector, void (*f)(void *))
{
    vector_t *vect = _get_vector_struct(vector);
    int null_value = 0;

    if (vect->stored == 0)
        return;
    if (f)
        f(vector + ((vect->stored - 1) * vect->size));
    for (
        size_t i = (vect->stored - 1) * vect->size;
        i < vect->stored * vect->size;
        i++
        ) {
        memcpy((((void *)vect) + sizeof(vector_t)) + i,
            &null_value, 1);
        }
    vect->stored -=1;
}
