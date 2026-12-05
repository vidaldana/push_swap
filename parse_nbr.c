/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_nbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paco <paco@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 17:10:21 by username          #+#    #+#             */
/*   Updated: 2026/11/28 16:29:11 by preynaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_valid_format(char *s)
{
	int	k;

	k = 0;
	if (s[k] == '+' || s[k] == '-')
		k++;
	if (s[k] < '0' || s[k] > '9')
		return (0);
	while (s[k] >= '0' && s[k] <= '9')
		k++;
	return (s[k] == '\0');
}

int	safe_atoi(char *s, int *out)
{
	long	nb;
	int		sign;
	int		k;

	nb = 0;
	sign = 1;
	k = 0;
	if (s[k] == '+' || s[k] == '-')
	{
		if (s[k] == '-')
			sign = -1;
		k++;
	}
	while (s[k])
	{
		nb = nb * 10 + (s[k] - '0');
		if (sign * nb > INT_MAX || sign * nb < INT_MIN)
			return (0);
		k++;
	}
	*out = (int)(sign * nb);
	return (1);
}

static int	is_duplicate(int start, int i, char **argv, int value)
{
	int	other;

	while (start < i)
	{
		safe_atoi(argv[start], &other);
		if (other == value)
			return (1);
		start++;
	}
	return (0);
}

int	check_numbers(int start, int argc, char **argv)
{
	int	i;
	int	value;

	i = start;
	while (i < argc)
	{
		if (!is_valid_format(argv[i]) || !safe_atoi(argv[i], &value))
			return (0);
		if (is_duplicate(start, i, argv, value))
			return (0);
		i++;
	}
	return (1);
}
