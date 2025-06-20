##
## EPITECH PROJECT, 2023
## makefile miniprintf
## File description:
## Makefile for ZAPPY WOUHOUUUU
##

SERVER_NAME = zappy_server
GRAPHIC_NAME = zappy_client
AI_NAME = zappy_ai

all: $(SERVER_NAME) $(AI_NAME) $(GRAPHIC_NAME)

$(SERVER_NAME):
	make -C server
	mv server/$@ $@

$(GRAPHIC_NAME):
	cd graphics; mkdir build; cmake -S . build; cmake --build build
	mv graphics/$@ $@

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
	$(RM) -r graphics/build
	$(RM) $(GRAPHIC_NAME)

re: fclean all

tests_run:
	make $@ -C  server

.PHONY: all clean fclean re
