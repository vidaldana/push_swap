/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   machine_ops.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:23:24 by danvidal          #+#    #+#             */
/*   Updated: 2026/12/05 02:20:20 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_list	*last_node(t_list *s)
{
	while (s->next)
		s = s->next;
	return (s);
}

int	stack_swap(t_list **s)
{
	t_list	*first;
	t_list	*second;

	if (!*s || !(*s)->next)
		return (0);
	first = *s;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*s = second;
	return (1);
}

int	stack_push(t_list **src, t_list **dst)
{
	t_list	*node;

	if (!*src)
		return (0);
	node = *src;
	*src = node->next;
	node->next = *dst;
	*dst = node;
	return (1);
}

int	stack_rotate(t_list **s)
{
	t_list	*node;
	t_list	*last;

	if (!*s || !(*s)->next)
		return (0);
	node = *s;
	last = last_node(node);
	*s = node->next;
	node->next = NULL;
	last->next = node;
	return (1);
}
