/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: preynaud <preynaud@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:05:59 by preynaud          #+#    #+#             */
/*   Updated: 2026/12/05 16:22:58 by preynaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_bit(t_list *s, int bit, int val)
{
	int	n;

	n = 0;
	while (s)
	{
		if (val < 0 || ((s->index >> bit) & 1) == val)
			n++;
		s = s->next;
	}
	return (n);
}

static void	restore(t_ctx *c, int k, int turned, t_op op)
{
	t_op	rev;

	rev = RRA;
	if (op == RB)
		rev = RRB;
	if (k > turned)
	{
		while (turned-- > 0)
			machine_apply(c, rev);
		return ;
	}
	while (k-- > 0)
		machine_apply(c, op);
}

static void	scan(t_ctx *c, int bit, t_op push, t_op rot)
{
	t_list	**s;
	int		left;
	int		size;
	int		turned;

	s = &c->a;
	if (push == PA)
		s = &c->b;
	left = count_bit(*s, bit, push == PA);
	size = count_bit(*s, bit, -1) - left;
	turned = 0;
	while (left > 0)
	{
		if ((((*s)->index >> bit) & 1) == (push == PA))
		{
			machine_apply(c, push);
			left--;
		}
		else
		{
			machine_apply(c, rot);
			turned++;
		}
	}
	restore(c, size - turned, turned, rot);
}

static void	sort_small(t_ctx *c)
{
	while (count_bit(c->a, 0, -1) > 3)
	{
		if (c->a->index < c->n - 3)
			machine_apply(c, PB);
		else
			machine_apply(c, RA);
	}
	if (c->a->index == c->n - 1)
		machine_apply(c, RA);
	else if (c->a->next->index == c->n - 1)
		machine_apply(c, RRA);
	if (c->a->index > c->a->next->index)
		machine_apply(c, SA);
	while (c->b)
		machine_apply(c, PA);
	if (c->a->index > c->a->next->index)
		machine_apply(c, SA);
}

void	sort_complex(t_ctx *c)
{
	int	bits;
	int	j;

	if (c->n < 2 || count_inversions(c->a) == 0)
		return ;
	if (c->n <= 5)
	{
		sort_small(c);
		return ;
	}
	bits = 0;
	while (((c->n - 1) >> bits) != 0)
		bits++;
	j = 0;
	while (j < bits)
	{
		scan(c, j, PB, RA);
		if (j + 1 < bits)
			scan(c, j + 1, PA, RB);
		j++;
	}
	while (c->b)
		machine_apply(c, PA);
}
