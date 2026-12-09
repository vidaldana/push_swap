/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   emit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:22:03 by danvidal          #+#    #+#             */
/*   Updated: 2026/11/30 16:27:11 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static char	*op_name(t_op op)
{
	static char	*names[OP_COUNT] = {
		"sa",
		"sb",
		"ss",
		"pa",
		"pb",
		"ra",
		"rb",
		"rr",
		"rra",
		"rrb",
		"rrr"
	};

	return (names[op]);
}

void	emit(t_ctx *c, t_op op)
{
	if (!c->bench)
	{
		ft_putstr_fd(op_name(op), 1);
		ft_putchar_fd('\n', 1);
	}
	c->count[op]++;
}
