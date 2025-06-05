##
## EPITECH PROJECT, 2023
## makefile miniprintf
## File description:
## Makefile for miniprintd
##

SRC	=	$(addprefix src/,\
			ll_free.c \
			ll_pop_back.c \
			ll_pop_front.c \
			ll_push_back.c \
			ll_push_front.c \
			ll_size.c	\
		)

OBJ	=	$(SRC:.c=.o)

SRC_TEST = $(addprefix tests/,\
				simple_tests.c	\
			)

OBJ_TEST	=	$(SRC_TEST:.c=.o)

NAME	=	liblinked_lists.a

HEADER_NAME = linked_lists.h

CPPFLAGS	=	-iquote./include

CFLAGS	+=	-Wall -Wextra

TEST_NAME = unit_tests

TEST_FLAGS	=	--coverage

TEST_LIB	=	-lcriterion

all:	$(NAME)

$(NAME):	$(OBJ)
	ar rc $@ $^

project:	$(NAME)
	cp $(NAME) ../
	cp include/$(HEADER_NAME) ../../include/

clean:
	$(RM) $(OBJ)

fclean:	clean tests_clean
	$(RM) $(NAME)
	$(RM) ../$(NAME)
	$(RM) ../include/$(HEADER_NAME)

re:	fclean all

$(TEST_NAME):	$(OBJ_TEST)
	$(CC) -o $(TEST_NAME) $(CFLAGS) $(CPPFLAGS)	\
	$(OBJ_TEST) $(SRC)	\
	$(TEST_FLAGS) $(TEST_LIB)

asan_tests: CC = clang -fsanitize=address
asan_tests: fclean	tests_run

tests_run:	$(TEST_NAME)
	./$(TEST_NAME)

tests_clean:
	$(RM) $(OBJ_TEST)
	$(RM) *.gcda
	$(RM) *.gcno
	$(RM) coverage*
	$(RM) unit_tests

.PHONY: all clear fclean re tests_run tests_clean project
