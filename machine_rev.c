/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   machine_rev.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:38:21 by danvidal          #+#    #+#             */
/*   Updated: 2026/12/05 03:19:02 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_list	*before_last(t_list *s)
{
	while (s->next->next)
		s = s->next;
	return (s);
}

int	stack_rrotate(t_list **s)
{
	t_list	*before;
	t_list	*last;

	if (!*s || !(*s)->next)
		return (0);
	before = before_last(*s);
	last = before->next;
	before->next = NULL;
	last->next = *s;
	*s = last;
	return (1);
}
