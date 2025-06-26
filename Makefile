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
	cd graphics; mkdir build; cmake -S . build; cmake --build build -j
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

run_server_test: $(GRAPHIC_NAME)
	./zappy_server -c 2 -n test test2 -p 4242 -x 10 -y 10 -f 200

run_graphical_tests: $(GRAPHIC_NAME)
	python ./tests/graphicTests.py

run_ai_tests: $(AI_NAME)
	python ./tests/tests.py

functional_tests: all
	make -j 2 run_graphical_tests  run_ai_tests

tests_run: functional_tests
	make $@ -C  server

.PHONY: all clean fclean re
