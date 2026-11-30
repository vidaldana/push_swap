/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   parse_flag.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: preynaud <preynaud@student.42nice.fr>     #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/27 12:47:05 by preynaud         #+#    #+#              */
/*   Updated: 2026/11/28 11:40:15 by preynaud        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_algo(char *arg, t_algo *algo)
{
	if (ft_strncmp(arg, "--simple", 9) == 0)
		*algo = SIMPLE;
	else if (ft_strncmp(arg, "--medium", 9) == 0)
		*algo = MEDIUM;
	else if (ft_strncmp(arg, "--complex", 10) == 0)
		*algo = COMPLEX;
	else if (ft_strncmp(arg, "--adaptive", 11) == 0)
		*algo = ADAPTIVE;
	else
		return (0);
	return (1);
}

static int	set_flag(char *arg, t_ctx *c, int *algo_set)
{
	t_algo	algo;

	if (ft_strncmp(arg, "--bench", 8) == 0)
	{
		c->bench = 1;
		return (1);
	}
	if (!get_algo(arg, &algo))
		return (0);
	if (*algo_set && c->algo != algo)
		return (0);
	c->algo = algo;
	*algo_set = 1;
	return (1);
}

int	apply_flags(int argc, char **argv, t_ctx *c)
{
	int	i;
	int	algo_set;

	c->algo = ADAPTIVE;
	c->bench = 0;
	algo_set = 0;
	i = 1;
	while (i < argc && ft_strncmp(argv[i], "--", 2) == 0)
	{
		if (!set_flag(argv[i], c, &algo_set))
			return (0);
		i++;
	}
	return (i);
}
