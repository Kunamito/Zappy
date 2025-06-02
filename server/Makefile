##
## EPITECH PROJECT, 2023
## make file
## File description:
## makes stuff
##

SRC	=	$(addprefix src/,\
			main.c	\
		)	\

SRC_TEST	=

SRC_TO_TEST	=	$(filter-out src/main.c, $(SRC))

CPPFLAGS	=	-iquote./include

CFLAGS	+=	-Wall -Wextra

TEST_FLAGS	=	--coverage

LDFLAGS =	-L./lib -lvector

TEST_LIB	=	-lcriterion

CC	?=	gcc

OBJ	=	$(SRC:.c=.o)

OBJ_TEST	=	$(SRC_TEST:.c=.o)

NAME	=	zappy_server

TEST_NAME	=	unit_tests

all: libs $(NAME)

$(NAME):	$(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

libs:
	make project -C lib/lib_vector

clean:	libs_clean
	$(RM)  $(OBJ)

libs_clean:
	make clean -C lib/lib_vector

fclean:	clean  tests_clean libs_fclean
	$(RM) $(NAME)

libs_fclean:
	make fclean -C lib/lib_vector


re:	fclean all

debug: CFLAGS += -ggdb3
debug: re

asan: CC = clang -fsanitize=address
asan: re

$(TEST_NAME): libs $(OBJ_TEST)
	$(CC) -o $(TEST_NAME) $(CFLAGS) $(CPPFLAGS)	\
	$(OBJ_TEST) $(SRC_TO_TEST) $(LDFLAGS) $(LDLIB)	\
	$(TEST_FLAGS) $(TEST_LIB)

tests_run:	$(TEST_NAME)
	./$(TEST_NAME)
	make $@ -C lib/lib_vector

tests_clean:
	$(RM) *.gcda
	$(RM) *.gcno
	$(RM) coverage*
	$(RM) unit_tests

coverage:
	gcovr --html-details coverage && firefox coverage

.PHONY: all clean fclean re debug tests_run coverage tests_clean
