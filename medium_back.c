/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_back.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:27:15 by danvidal          #+#    #+#             */
/*   Updated: 2026/12/05 23:42:15 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	max_pos(t_list *b)
{
	int		pos;
	int		best;
	int		max_index;
	t_list	*current;

	pos = 0;
	best = 0;
	max_index = b->index;
	current = b;
	while (current)
	{
		if (current->index > max_index)
		{
			max_index = current->index;
			best = pos;
		}
		pos++;
		current = current->next;
	}
	return (best);
}

static void	bring_max(t_ctx *c, int pos, int size)
{
	int	i;

	i = 0;
	if (pos <= size / 2)
	{
		while (i < pos)
		{
			machine_apply(c, RB);
			i++;
		}
	}
	else
	{
		while (i < size - pos)
		{
			machine_apply(c, RRB);
			i++;
		}
	}
}

void	medium_back(t_ctx *c)
{
	int	size;

	size = c->n;
	while (size > 0)
	{
		bring_max(c, max_pos(c->b), size);
		machine_apply(c, PA);
		size--;
	}
}
