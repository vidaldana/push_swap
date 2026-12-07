/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: preynaud <preynaud@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 21:37:29 by preynaud          #+#    #+#             */
/*   Updated: 2026/12/05 21:37:29 by preynaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

long	count_inversions(t_list *a)
{
	long	count;
	t_list	*cmp;

	count = 0;
	while (a)
	{
		cmp = a->next;
		while (cmp)
		{
			if (a->value > cmp->value)
				count++;
			cmp = cmp->next;
		}
		a = a->next;
	}
	return (count);
}
