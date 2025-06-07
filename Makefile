##
## EPITECH PROJECT, 2023
## makefile miniprintf
## File description:
## Makefile for ZAPPY WOUHOUUUU
##

SERVER_NAME = zappy_server
AI_NAME = zappy_ai

all: $(SERVER_NAME) $(AI_NAME)

$(SERVER_NAME):
	make -C server
	mv server/$@ $@

$(AI_NAME):
	make -C ai
	mv ai/$@ $@

clean:
	make $@ -C  server
	make $@ -C  ai

fclean: clean
	make $@ -C  server
	$(RM) $(SERVER_NAME)
	make $@ -C  ai
	$(RM) $(AI_NAME)

re: fclean all

tests_run:
	make $@ -C  server

.PHONY: all clean fclean re
