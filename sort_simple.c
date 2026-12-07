/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:49:39 by danvidal          #+#    #+#             */
/*   Updated: 2026/12/05 14:14:43 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_sorted(t_list *a)
{
	while (a && a->next)
	{
		if (a->index > a->next->index)
		{
			return (0);
		}
		a = a->next;
	}
	return (1);
}

static int	min_pos(t_list *a)
{
	int	min;
	int	pos;
	int	i;

	min = a->index;
	pos = 0;
	i = 0;
	while (a)
	{
		if (a->index < min)
		{
			min = a->index;
			pos = i;
		}
		a = a->next;
		i++;
	}
	return (pos);
}

static void	bring_to_top(t_ctx *c, int pos, int size)
{
	if (pos <= size / 2)
	{
		while (pos > 0)
		{
			machine_apply(c, RA);
			pos--;
		}
	}
	else
	{
		while (pos < size)
		{
			machine_apply(c, RRA);
			pos++;
		}
	}
}

void	sort_simple(t_ctx *c)
{
	int	size;

	size = c->n;
	while (!is_sorted(c->a))
	{
		bring_to_top(c, min_pos(c->a), size);
		machine_apply(c, PB);
		size--;
	}
	while (c->b)
	{
		machine_apply(c, PA);
	}
}
