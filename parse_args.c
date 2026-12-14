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

static char	*join_args(int argc, char **argv, int start)
{
	char	*str;
	size_t	len;
	size_t	k;
	int		i;

	len = 0;
	i = start;
	while (i < argc)
	{
		if (!*argv[i])
			return (NULL);
		len += ft_strlen(argv[i++]) + 1;
	}
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	while (--i >= start)
	{
		str[--len] = ' ';
		k = ft_strlen(argv[i]);
		while (k > 0)
			str[--len] = argv[i][--k];
	}
	return (str);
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

static int	put_args(t_ctx *c, char **tab)
{
	int	n;
	int	ok;

	n = 0;
	while (tab[n])
		n++;
	ok = (n > 0 && check_numbers(0, n, tab) && fill_stack(c, tab, 0, n));
	if (ok)
		set_index(c->a);
	n = 0;
	while (tab[n])
		free(tab[n++]);
	free(tab);
	return (ok);
}

int	parse_args(int argc, char **argv, t_ctx *c)
{
	int		start;
	char	*str;
	char	**tab;

	c->a = NULL;
	c->b = NULL;
	c->n = 0;
	start = apply_flags(argc, argv, c);
	if (start == 0)
		return (0);
	if (start == argc)
		return (1);
	str = join_args(argc, argv, start);
	if (!str)
		return (0);
	tab = ft_split(str, ' ');
	free(str);
	if (!tab)
		return (0);
	return (put_args(c, tab));
}
