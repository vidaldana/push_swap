/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: preynaud <preynaud@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 09:18:10 by preynaud          #+#    #+#             */
/*   Updated: 2026/12/08 12:17:39 by preynaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_stack(t_list **s)
{
	t_list	*tmp;

	while (*s)
	{
		tmp = (*s)->next;
		free(*s);
		*s = tmp;
	}
}

void	error_exit(t_ctx *c)
{
	if (c)
	{
		free_stack(&c->a);
		free_stack(&c->b);
	}
	write(2, "Error\n", 6);
	exit(1);
}
