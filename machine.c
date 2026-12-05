/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   machine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 05:50:16 by danvidal          #+#    #+#             */
/*   Updated: 2026/12/05 06:38:40 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	apply_swap(t_ctx *c, t_op op)
{
	int	r;

	r = 0;
	if (op == SA || op == SS)
		r |= stack_swap(&c->a);
	if (op == SB || op == SS)
		r |= stack_swap(&c->b);
	return (r);
}

static int	apply_push(t_ctx *c, t_op op)
{
	int	r;

	r = 0;
	if (op == PA)
		r = stack_push(&c->b, &c->a);
	if (op == PB)
		r = stack_push(&c->a, &c->b);
	return (r);
}

static int	apply_rot(t_ctx *c, t_op op)
{
	int	r;

	r = 0;
	if (op == RA || op == RR)
		r |= stack_rotate(&c->a);
	if (op == RB || op == RR)
		r |= stack_rotate(&c->b);
	return (r);
}

static int	apply_rrot(t_ctx *c, t_op op)
{
	int	r;

	r = 0;
	if (op == RRA || op == RRR)
		r |= stack_rrotate(&c->a);
	if (op == RRB || op == RRR)
		r |= stack_rrotate(&c->b);
	return (r);
}

void	machine_apply(t_ctx *c, t_op op)
{
	int	effect;

	effect = apply_swap(c, op) | apply_push(c, op);
	effect |= apply_rot(c, op) | apply_rrot(c, op);
	if (effect)
		emit(c, op);
}
