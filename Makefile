##
## EPITECH PROJECT, 2023
## makefile miniprintf
## File description:
## Makefile for ZAPPY WOUHOUUUU
##

SERVER_NAME = zappy_server

all: $(SERVER_NAME)

$(SERVER_NAME):
	make -C server
	mv server/$@ $@

clean:
	make $@ -C  server

fclean:
	make $@ -C  server

re:
	make $@ -C  server

tests_run:
	make $@ -C  server

.PHONY: all clean fclean re
