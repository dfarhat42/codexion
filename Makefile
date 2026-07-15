# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/07/11 13:55:30 by dfarhat           #+#    #+#              #
#    Updated: 2026/07/15 12:14:39 by dfarhat          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = codexion
CC = cc
C_FLAGS = -Wall -Wextra -Werror -pthread
FILES = dongles.c heap.c heap_2.c heap_utils.c misc_utils.c misc_utils_2.c\
		parser.c parser_utils.c routines.c simulation.c main.c
OBJECTS = $(FILES:.c=.o)

.PHONY: clean fclean all re

all: $(NAME)

$(NAME): $(OBJECTS)
	$(CC) $(C_FLAGS) $^ -o $@

%.o: %.c codexion.h
	$(CC) $(C_FLAGS) -c $< -o $@ -pthread

clean:
	rm -f $(OBJECTS)

fclean:
	rm -f $(OBJECTS)
	rm -f $(NAME)

re: fclean all
