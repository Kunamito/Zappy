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

tiny_clean:
	$(RM) $(SERVER_NAME)
	$(RM) $(GRAPHIC_NAME)
	$(RM) $(AI_NAME)

fclean: clean
	make $@ -C  server
	$(RM) $(SERVER_NAME)
	make $@ -C  ai
	$(RM) $(AI_NAME)
	$(RM) -r graphics/build
	$(RM) $(GRAPHIC_NAME)

r: tiny_clean all

re: fclean all

run_server_test: $(GRAPHIC_NAME)
	./zappy_server -c 2 -n test test2 -p 4242 -x 10 -y 10 -f 200

run_graphical_tests: $(GRAPHIC_NAME)
	python ./tests/graphicTests.py

run_ai_tests: $(AI_NAME)
	python ./tests/tests.py

functional_tests: all
	make -j 2 run_graphical_tests  run_ai_tests

unit_tests: all
	make tests_run -C  server
	./graphics/tests_exe

tests_run: functional_tests unit_tests

graphics_coverage:
	gcovr ./graphics --exclude .*googletest.* --html-details /tmp/client_coverage.html && ${BROWSER} /tmp/client_coverage.html

server_coverage:
	make coverage -C server

coverage: server_coverage graphics_coverage

.PHONY: all clean fclean re
