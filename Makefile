# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/28 17:30:11 by danvidal          #+#    #+#              #
#    Updated: 2026/11/28 17:32:35 by danvidal         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I.

SRCS_PARSE	= parse_flag.c parse_int.c parse_token.c parse_values.c \
			  build_stack.c parse_args.c
SRCS_MACHINE	= machine.c machine_ops.c machine_rev.c emit.c node_rank.c
SRCS_ALGO	= disorder.c sort_simple.c sort_medium.c sort_complex.c \
			  sort_adaptive.c
SRCS_MAIN	= main.c bench.c error.c
SRCS_UTILS	= utils/utils_str.c utils/utils_split.c utils/utils_put.c \
			  utils/utils_list.c utils/utils_mem.c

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