/*
** EPITECH PROJECT, 2024
** vector
** File description:
** v_size
*/

#include <stddef.h>
#include "vector.h"

size_t vector_size(void *vector)
{
    vector_t *vect = get_vector_struct(vector);

    return vect->stored;
}
