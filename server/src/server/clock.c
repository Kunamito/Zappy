/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdio.h>
#include <sys/types.h>
#include "time.h"

ssize_t get_now(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1) {
        perror("clock_gettime");
        return -1;
    }
    return (size_t)ts.tv_sec * 1000U + ((size_t)ts.tv_nsec / 1000000);
}
