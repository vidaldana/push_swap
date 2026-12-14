/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: preynaud <preynaud@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:41:54 by preynaud          #+#    #+#             */
/*   Updated: 2026/12/14 21:33:00 by preynaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "utils.h"

typedef struct s_list
{
	int				value;
	int				index;
	struct s_list	*next;
}	t_list;

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_COUNT
}	t_op;

typedef enum e_algo
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}	t_algo;

typedef struct s_ctx
{
	t_list	*a;
	t_list	*b;
	int		n;
	t_algo	algo;
	int		bench;
	long	inversions;
	size_t	count[OP_COUNT];
}	t_ctx;

int		apply_flags(int argc, char **argv, t_ctx *c);

int		parse_args(int argc, char **argv, t_ctx *c);
int		check_numbers(int start, int argc, char **argv);
int		safe_atoi(char *s, int *out);

void	machine_apply(t_ctx *c, t_op op);
void	emit(t_ctx *c, t_op op);
int		stack_swap(t_list **s);
int		stack_push(t_list **src, t_list **dst);
int		stack_rotate(t_list **s);
int		stack_rrotate(t_list **s);

long	count_inversions(t_list *a);

void	sort_simple(t_ctx *c);
void	sort_medium(t_ctx *c);
void	medium_back(t_ctx *c);
void	sort_complex(t_ctx *c);
void	sort_adaptive(t_ctx *c);
void	sort_small(t_ctx *c);

void	bench_print(t_ctx *c);

void	error_exit(t_ctx *c);
void	free_stack(t_list **s);

#endif
