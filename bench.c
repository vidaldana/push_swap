/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danvidal <danvidal@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 21:24:11 by danvidal          #+#    #+#             */
/*   Updated: 2026/12/09 03:52:19 by danvidal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	put_disorder(long inv, long n)
{
	long	paires;
	long	p;

	ft_putstr_fd("[bench] disorder: ", 2);
	if (n < 2)
	{
		ft_putstr_fd("0.00%\n", 2);
		return ;
	}
	paires = n * (n - 1) / 2;
	p = (inv * 10000 + paires / 2) / paires;
	ft_putnbr_fd((int)(p / 100), 2);
	ft_putstr_fd(".", 2);
	if (p % 100 < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd((int)(p % 100), 2);
	ft_putstr_fd("%\n", 2);
}

static void	put_class(long inv, long n)
{
	long	paires;

	if (n < 2)
	{
		ft_putstr_fd("O(n²)", 2);
		return ;
	}
	paires = n * (n - 1) / 2;
	if (inv * 5 < paires)
		ft_putstr_fd("O(n²)", 2);
	else if (inv * 2 < paires)
		ft_putstr_fd("O(n√n)", 2);
	else
		ft_putstr_fd("O(n log n)", 2);
}

static void	put_strategy(t_ctx *c)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (c->algo == SIMPLE)
		ft_putstr_fd("Simple / O(n²)", 2);
	else if (c->algo == MEDIUM)
		ft_putstr_fd("Medium / O(n√n)", 2);
	else if (c->algo == COMPLEX)
		ft_putstr_fd("Complex / O(n log n)", 2);
	else if (c->algo == ADAPTIVE)
	{
		ft_putstr_fd("Adaptive / ", 2);
		put_class(c->inversions, c->n);
	}
	ft_putstr_fd("\n", 2);
}

static void	put_counts(t_ctx *c)
{
	ft_putstr_fd("[bench] sa: ", 2);
	ft_putnbr_fd((int)c->count[SA], 2);
	ft_putstr_fd(" sb: ", 2);
	ft_putnbr_fd((int)c->count[SB], 2);
	ft_putstr_fd(" ss: ", 2);
	ft_putnbr_fd((int)c->count[SS], 2);
	ft_putstr_fd(" pa: ", 2);
	ft_putnbr_fd((int)c->count[PA], 2);
	ft_putstr_fd(" pb: ", 2);
	ft_putnbr_fd((int)c->count[PB], 2);
	ft_putstr_fd("\n[bench] ra: ", 2);
	ft_putnbr_fd((int)c->count[RA], 2);
	ft_putstr_fd(" rb: ", 2);
	ft_putnbr_fd((int)c->count[RB], 2);
	ft_putstr_fd(" rr: ", 2);
	ft_putnbr_fd((int)c->count[RR], 2);
	ft_putstr_fd(" rra: ", 2);
	ft_putnbr_fd((int)c->count[RRA], 2);
	ft_putstr_fd(" rrb: ", 2);
	ft_putnbr_fd((int)c->count[RRB], 2);
	ft_putstr_fd(" rrr: ", 2);
	ft_putnbr_fd((int)c->count[RRR], 2);
	ft_putstr_fd("\n", 2);
}

void	bench_print(t_ctx *c)
{
	size_t	total;
	int		i;

	put_disorder(c->inversions, c->n);
	put_strategy(c);
	total = 0;
	i = 0;
	while (i < OP_COUNT)
	{
		total += c->count[i];
		i++;
	}
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd((int)total, 2);
	ft_putstr_fd("\n", 2);
	put_counts(c);
}
