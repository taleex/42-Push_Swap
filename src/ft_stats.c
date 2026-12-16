/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_stats.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luisdos <luisdos@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:42:47 by luisdos           #+#    #+#             */
/*   Updated: 2026/11/30 20:42:47 by luisdos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_init_stats(t_stats *bench)
{
	bench->total = 0;
	bench->sa = 0;
	bench->sb = 0;
	bench->ss = 0;
	bench->pa = 0;
	bench->pb = 0;
	bench->ra = 0;
	bench->rb = 0;
	bench->rr = 0;
	bench->rra = 0;
	bench->rrb = 0;
	bench->rrr = 0;
}

static void	ft_putsize_fd(size_t size, int fd)
{
	if (size >= 10)
		ft_putsize_fd(size / 10, fd);
	ft_putchar_fd((size % 10) + '0', fd);
}

static void	ft_print_counter(char *text, size_t value)
{
	ft_putstr_fd(text, 2);
	ft_putsize_fd(value, 2);
}

void	ft_print_stats(t_stats *stats)
{
	ft_print_counter("[bench] total_ops: ", stats->total);
	ft_putchar_fd('\n', 2);
	ft_print_counter("[bench] sa: ", stats->sa);
	ft_print_counter(" sb: ", stats->sb);
	ft_print_counter(" ss: ", stats->ss);
	ft_print_counter(" pa: ", stats->pa);
	ft_print_counter(" pb: ", stats->pb);
	ft_putchar_fd('\n', 2);
	ft_print_counter("[bench] ra: ", stats->ra);
	ft_print_counter(" rb: ", stats->rb);
	ft_print_counter(" rr: ", stats->rr);
	ft_print_counter(" rra: ", stats->rra);
	ft_print_counter(" rrb: ", stats->rrb);
	ft_print_counter(" rrr: ", stats->rrr);
	ft_putchar_fd('\n', 2);
}

void	ft_print_disorder(double disorder)
{
	size_t	scaled;

	scaled = (size_t)(disorder * 10000.0 + 0.5);
	ft_print_counter("[bench] disorder: ", scaled / 100);
	ft_putchar_fd('.', 2);
	if (scaled % 100 < 10)
		ft_putchar_fd('0', 2);
	ft_print_counter("", scaled % 100);
	ft_putstr_fd("%\n", 2);
}
