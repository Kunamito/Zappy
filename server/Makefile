##
## EPITECH PROJECT, 2023
## make file
## File description:
## makes stuff
##

SRC	=	$(addprefix src/,\
			main.c	\
			zappy.c	\
			$(addprefix utils/,\
				integer_conversion.c	\
				uuid.c	\
			)	\
			$(addprefix argument_manager/,\
				fill_args.c	\
				fill_default.c	\
				map_flags.c	\
				server_flags.c	\
			)	\
			$(addprefix server/,\
				$(addprefix init/,\
					bind_server.c 	\
					close_client.c	\
					close_server.c	\
					init_client.c 	\
					init_server.c 	\
					init_map.c	\
				)	\
				$(addprefix managers/,\
					read_client.c	\
					remove_client.c	\
					write_client.c	\
				)	\
				$(addprefix simulation/,\
					simulation.c	\
					send_status.c	\
					$(addprefix unknow/,\
						handcheck.c	\
					)	\
					$(addprefix player/,\
						infos.c	\
						moving.c	\
						interactions.c	\
						incantation.c	\
						start_incantation.c	\
						broadcast.c	\
					)	\
					$(addprefix gui_requests/,\
						map_requests.c	\
						other_requests.c	\
						player_requests.c	\
					)	\
					$(addprefix gui_broadcasts/,\
						egg_broadcasts.c	\
						misc_broadcasts.c	\
						player_broadcasts.c	\
						incantation_broadcasts.c	\
					)	\
				)	\
				client_handling.c	\
				clock.c	\
				getters.c	\
				sigint_handler.c	\
				start.c	\
			)	\
		)	\

SRC_TEST	=

SRC_TO_TEST	=	$(filter-out src/main.c, $(SRC))

CPPFLAGS	=	-iquote./include

CFLAGS	+=	-Wall -Wextra -O3

TEST_FLAGS	=	--coverage

LDFLAGS =	-L./lib -lvector -llinked_lists -luuid -lm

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
	make project -C lib/lib_linked_lists

clean:	libs_clean
	$(RM)  $(OBJ)

libs_clean:
	make clean -C lib/lib_vector
	make clean -C lib/lib_linked_lists

fclean:	clean  tests_clean libs_fclean
	$(RM) $(NAME)

libs_fclean:
	make fclean -C lib/lib_vector
	make fclean -C lib/lib_linked_lists


re:	fclean all

debug: CFLAGS += -ggdb3
debug: re

asan: CC = clang -fsanitize=address
asan: re

tests_run: all
	make $@ -C lib/lib_vector
	make $@ -C lib/lib_linked_lists

tests_clean:
	$(RM) *.gcda
	$(RM) *.gcno
	$(RM) coverage*
	$(RM) unit_tests

coverage:
	gcovr --html-details coverage && firefox coverage

.PHONY: all clean fclean re debug tests_run coverage tests_clean
