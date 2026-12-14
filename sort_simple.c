/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:49:39 by danvidal          #+#    #+#             */
/*   Updated: 2026/12/13 19:55:34 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	split(t_ctx *c)
{
	int	i;
	int	last;
	int	pushed;

	i = 0;
	last = -1;
	pushed = 0;
	while (i < c->n)
	{
		if (c->a->index > last)
		{
			last = c->a->index;
			machine_apply(c, RA);
		}
		else
		{
			machine_apply(c, PB);
			pushed++;
		}
		i++;
	}
	return (pushed);
}

static int	target_pos(t_list *a, int rank)
{
	t_list	*head;
	int		pos;
	int		best;
	int		best_rank;

	head = a;
	pos = 0;
	best = -1;
	best_rank = 0;
	while (a)
	{
		if (a->index > rank && (best < 0 || a->index < best_rank))
		{
			best = pos;
			best_rank = a->index;
		}
		pos++;
		a = a->next;
	}
	if (best < 0)
		return (target_pos(head, -1));
	return (best);
}

static int	cheapest(t_list *b, t_list *a, int sa, int sb)
{
	int	j;
	int	best;
	int	best_cost;
	int	cost;

	j = 0;
	best = 0;
	best_cost = INT_MAX;
	while (b)
	{
		cost = target_pos(a, b->index);
		if (cost > sa / 2)
			cost = sa - cost;
		cost += j;
		if (j > sb / 2)
			cost += sb - 2 * j;
		if (cost < best_cost)
		{
			best_cost = cost;
			best = j;
		}
		j++;
		b = b->next;
	}
	return (best);
}

static void	spin(t_ctx *c, int pos, int size, int on_b)
{
	t_op	up;
	t_op	down;

	up = RA;
	down = RRA;
	if (on_b)
	{
		up = RB;
		down = RRB;
	}
	if (pos <= size / 2)
		while (pos-- > 0)
			machine_apply(c, up);
	else
		while (pos++ < size)
			machine_apply(c, down);
}

void	sort_simple(t_ctx *c)
{
	int	sb;
	int	sa;

	sb = split(c);
	sa = c->n - sb;
	while (sb > 0)
	{
		spin(c, cheapest(c->b, c->a, sa, sb), sb, 1);
		spin(c, target_pos(c->a, c->b->index), sa, 0);
		machine_apply(c, PA);
		sa++;
		sb--;
	}
	spin(c, target_pos(c->a, -1), c->n, 0);
}
