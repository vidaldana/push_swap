/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:36:06 by danvidal          #+#    #+#             */
/*   Updated: 2026/12/14 21:39:24 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	chunk_count(int n)
{
	int	r;
	int	k;

	r = 1;
	while ((r + 1) * (r + 1) <= n)
		r++;
	k = r / 2 - 1;
	if (k < 1)
		k = 1;
	return (k);
}

static int	in_chunk(t_list *a, int lo, int hi)
{
	return (a->index >= lo && a->index < hi);
}

static void	push_low(t_ctx *c, int lo, int hi, int left)
{
	if (left > 0 && !in_chunk(c->a, lo, hi))
		machine_apply(c, RR);
	else
		machine_apply(c, RB);
}

static void	push_chunk(t_ctx *c, int lo, int hi)
{
	int	mid;
	int	left;
	int	idx;

	mid = (lo + hi) / 2;
	left = hi - lo;
	while (left > 0)
	{
		idx = c->a->index;
		if (!in_chunk(c->a, lo, hi))
			machine_apply(c, RA);
		else
		{
			machine_apply(c, PB);
			left--;
			if (idx < mid)
				push_low(c, lo, hi, left);
		}
	}
}

void	sort_medium(t_ctx *c)
{
	int	k;
	int	i;

	if (count_inversions(c->a) == 0)
		return ;
	if (c->n <= 5)
	{
		sort_small(c);
		return ;
	}
	k = chunk_count(c->n);
	i = 0;
	while (i < k)
	{
		push_chunk(c, i * c->n / k, (i + 1) * c->n / k);
		i++;
	}
	medium_back(c);
}
