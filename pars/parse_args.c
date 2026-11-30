/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   parse_args.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: preynaud <preynaud@student.42nice.fr>     #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 12:24:56 by preynaud         #+#    #+#              */
/*   Updated: 2026/11/28 13:05:33 by preynaud        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
}

static int	fill_stack(t_ctx *c, char **tab, int start, int end)
{
	t_list	*node;
	t_list	*last;

	last = NULL;
	while (start < end)
	{
		node = malloc(sizeof(t_list));
		if (!node)
			return (0);
		safe_atoi(tab[start], &node->value);
		node->index = 0;
		node->next = NULL;
		if (!last)
			c->a = node;
		else
			last->next = node;
		last = node;
		c->n++;
		start++;
	}
	return (1);
}

static void	set_index(t_list *a)
{
	t_list	*cur;
	t_list	*cmp;

	cur = a;
	while (cur)
	{
		cur->index = 0;
		cmp = a;
		while (cmp)
		{
			if (cmp->value < cur->value)
				cur->index++;
			cmp = cmp->next;
		}
		cur = cur->next;
	}
}

static int	put_args(t_ctx *c, char **tab, int start, int end)
{
	if (start >= end || !check_numbers(start, end, tab))
		return (0);
	if (!fill_stack(c, tab, start, end))
		return (0);
	set_index(c->a);
	return (1);
}

int	parse_args(int argc, char **argv, t_ctx *c)
{
	int		start;
	int		n;
	int		ok;
	char	**tab;

	c->a = NULL;
	c->b = NULL;
	c->n = 0;
	start = apply_flags(argc, argv, c);
	if (start == 0)
		return (0);
	if (start == argc)
		return (1);
	if (argc - start > 1)
		return (put_args(c, argv, start, argc));
	tab = ft_split(argv[start], ' ');
	if (!tab)
		return (0);
	n = 0;
	while (tab[n])
		n++;
	ok = put_args(c, tab, 0, n);
	free_tab(tab);
	return (ok);
}
