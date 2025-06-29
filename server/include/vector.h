/*
** EPITECH PROJECT, 2024
** include
** File description:
** vectors
*/

#ifndef VECTOR_HPP
    #define VECTOR_HPP

    #include <stdbool.h>
    #include <stddef.h>
    #include <stdarg.h>
    #include <unistd.h>

typedef struct vector_s {
    size_t capacity;
    size_t stored;
    size_t size;
}vector_t;

// functions
void *init_vector(size_t size);
void *init_vector_length(size_t size, size_t lenght);
void free_vector(void *vector, void (*)(void *));
void *push_back_vector(void *vector, void const *data);
vector_t *resize_vector(vector_t *vector, size_t new_size);
void popback_vector(void *vector, void (*)(void *));
size_t vector_size(void *vector);
void *push_front_vector(void *vector, void const *data);
void *push_index_vector(void *vector, size_t index, void const *data);
void popfront_vector(void *vector, void (*)(void *));
void pop_index_vector(void *vector, size_t index, void (*)(void *));
void *concat_vector(int nb_of_vectors, ...);
void quick_sort_vector(void *vector,
    int (*function)(void *first, void *second));
ssize_t index_of_vector(void *vector, void *to_find);
void *filter_vector(void *vector, bool (*function)(void *value));
void *rem_duplicates_vector(void *vector);

// internal used functions
vector_t *get_vector_struct(void *vector);
bool sort(vector_t *vect, int low, int high,
    int (*function)(void *first, void *second));
bool compare_bytes(char *first, char *second, size_t n);


static const size_t INIT_SIZE = 5;

#endif
