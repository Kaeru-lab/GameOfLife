##
## EPITECH PROJECT, 2026
## gameoflife
## File description:
## Compile the gameoflife project
##
 
NAME    =   geudeuxlavy

SRC = 	src/game_of_life.c	\
		src/map_modif.c	\
		src/previsions.c	\
		src/setup.c	\
 
OBJ =   $(SRC:.c=.o)
 
CFLAGS  =   -Wall -Wextra -g3
 
CPPFLAGS = -Iinclude

LIBS = -lcsfml-graphics -lcsfml-window -lcsfml-system
 
CC  =   epiclang
 
all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME) $(LIBS)

clean:
	rm -f $(OBJ)
	rm -f *~
	rm -f *#
	rm -f *.gc*
 
fclean: clean
	rm -f $(NAME)
 
re:
	make fclean
	make $(NAME)

.PHONY  =   all clean fclean re tests_run
