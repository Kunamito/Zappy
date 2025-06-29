##
## EPITECH PROJECT, 2023
## make file
## File description:
## makes stuff
##

NAME	=	zappy_ai

all: $(NAME)

$(NAME):
	python3 -m venv .venv
	./.venv/bin/pip install -r ./requirements.txt
	./.venv/bin/pyinstaller ./main.py -F -n $(NAME)
	mv ./dist/$(NAME) ./

clean:
	find . -type f -name '*.pyc' -delete

fclean:	clean
	$(RM) $(NAME)
	find . -type f -name '*.pyc' -delete

re:	fclean all

.PHONY: all clean fclean re
