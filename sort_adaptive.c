/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: preynaud <preynaud@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 20:56:56 by preynaud          #+#    #+#             */
/*   Updated: 2026/12/05 21:42:25 by preynaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_adaptive(t_ctx *c)
{
	double	disorder;

	if (c->n < 2 || c->inversions == 0)
		return ;
	disorder = (double)c->inversions / ((long)c->n * (c->n - 1) / 2);
	if (disorder < 0.2)
		sort_simple(c);
	else if (disorder < 0.5)
		sort_medium(c);
	else
		sort_complex(c);
}
/*mettre c->inversions = count_inversions(c->a); apres le parse*/
