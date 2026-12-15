/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_back.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:27:15 by danvidal          #+#    #+#             */
/*   Updated: 2026/12/14 23:22:06 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	pos_of(t_list *b, int rank)
{
	int	pos;

	pos = 0;
	while (b->index != rank)
	{
		pos++;
		b = b->next;
	}
	return (pos);
}

static int	dist(int pos, int size)
{
	if (pos <= size / 2)
		return (pos);
	return (size - pos);
}

static void	take(t_ctx *c, int rank, int size)
{
	int	pos;
	int	i;

	pos = pos_of(c->b, rank);
	i = 0;
	while (i < dist(pos, size))
	{
		if (pos <= size / 2)
			machine_apply(c, RB);
		else
			machine_apply(c, RRB);
		i++;
	}
	machine_apply(c, PA);
}

void	medium_back(t_ctx *c)
{
	int	size;
	int	p1;
	int	p2;

	size = c->n;
	while (size > 0)
	{
		p1 = dist(pos_of(c->b, size - 1), size);
		p2 = size;
		if (size > 1)
			p2 = dist(pos_of(c->b, size - 2), size);
		if (p2 < p1)
		{
			take(c, size - 2, size);
			take(c, size - 1, size - 1);
			machine_apply(c, SA);
			size -= 2;
		}
		else
		{
			take(c, size - 1, size);
			size--;
		}
	}
}
