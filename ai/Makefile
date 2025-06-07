##
## EPITECH PROJECT, 2023
## make file
## File description:
## makes stuff
##

NAME	=	zappy_ai

all: $(NAME)

$(NAME):
	cp main.py $(NAME)
	chmod +x $(NAME)

clean:
	find . -type f -name '*.pyc' -delete

fclean:	clean
	$(RM) $(NAME)
	find . -type f -name '*.pyc' -delete

re:	fclean all

.PHONY: all clean fclean re
