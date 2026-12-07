# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/28 17:30:11 by danvidal          #+#    #+#              #
#    Updated: 2026/12/07 20:05:08 by danvidal         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I.

SRCS_PARSE	= parse_flag.c parse_nbr.c parse_args.c
SRCS_MACHINE	= machine.c machine_ops.c machine_rev.c emit.c
SRCS_ALGO	= disorder.c sort_simple.c sort_medium.c medium_back.c \
			  sort_complex.c sort_adaptive.c
SRCS_MAIN	= main.c bench.c error.c
SRCS_UTILS	= utils_str.c utils_split.c utils_put.c utils_mem.c

SRCS		= $(SRCS_PARSE) $(SRCS_MACHINE) $(SRCS_ALGO) $(SRCS_MAIN) \
			  $(SRCS_UTILS)
OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h utils.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
