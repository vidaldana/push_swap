/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:41:54 by paco              #+#    #+#             */
/*   Updated: 2026/11/28 17:32:32 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "utils.h"

typedef enum e_op
{ SA, SB, SS, PA, PB, RA, RB, RR, RRA, RRB, RRR, OP_COUNT }	t_op;

typedef enum e_algo
{ SIMPLE, MEDIUM, COMPLEX, ADAPTIVE }	t_algo;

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

/* parsing : args, intparse, ranking */
int		parse_args(int argc, char **argv, t_ctx *c);
/* machine + emit : applique, imprime, compte */
void	machine_apply(t_ctx *c, t_op op);
/* disorder */
long	count_inversions(t_list *a);
/* strategies */
void	sort_simple(t_ctx *c);
void	sort_medium(t_ctx *c);
void	sort_complex(t_ctx *c);
void	sort_adaptive(t_ctx *c);
/* bench */
void	bench_print(t_ctx *c);
/* sortie d’erreur et libération */
void	error_exit(t_ctx *c);

#endif
