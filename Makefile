##
## EPITECH PROJECT, 2023
## makefile miniprintf
## File description:
## Makefile for ZAPPY WOUHOUUUU
##

SERVER_NAME = zappy_server
GRAPHIC_NAME = zappy_client

all: $(SERVER_NAME) $(GRAPHIC_NAME)

$(SERVER_NAME):
	make -C server
	mv server/$@ $@

$(GRAPHIC_NAME):
	cd graphics; mkdir build; cmake -S . build; cmake --build build
	mv graphics/$@ $@


clean:
	make $@ -C  server

fclean:
	make $@ -C  server

re:
	make $@ -C  server

tests_run:
	make $@ -C  server

.PHONY: all clean fclean re
