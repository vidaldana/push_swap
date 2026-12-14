/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: preynaud <preynaud@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:24:02 by preynaud          #+#    #+#             */
/*   Updated: 2026/12/09 22:57:16 by preynaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	run_sort(t_ctx *c)
{
	if (c->algo == SIMPLE)
		sort_simple(c);
	else if (c->algo == MEDIUM)
		sort_medium(c);
	else if (c->algo == COMPLEX)
		sort_complex(c);
	else
		sort_adaptive(c);
}

int	main(int argc, char **argv)
{
	t_ctx	c;

	ft_bzero(&c, sizeof(t_ctx));
	if (argc < 2)
		return (0);
	if (!parse_args(argc, argv, &c))
		error_exit(&c);
	c.inversions = count_inversions(c.a);
	if (c.inversions > 0)
		run_sort(&c);
	if (c.bench && c.n > 0)
		bench_print(&c);
	free_stack(&c.a);
	free_stack(&c.b);
	return (0);
}
