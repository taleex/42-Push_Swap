/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strategy.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorgferr <jorgferr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 17:36:28 by luisdos           #+#    #+#             */
/*   Updated: 2026/11/25 11:26:38 by jorgferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_strategy	ft_parse_strategy(const char *arg)
{
	if (!arg)
		return (STRATEGY_INVALID);
	if (ft_strncmp(arg, "--simple", 9) == 0)
		return (STRATEGY_SIMPLE);
	if (ft_strncmp(arg, "--medium", 9) == 0)
		return (STRATEGY_MEDIUM);
	if (ft_strncmp(arg, "--complex", 10) == 0)
		return (STRATEGY_COMPLEX);
	if (ft_strncmp(arg, "--adaptive", 11) == 0)
		return (STRATEGY_ADAPTIVE);
	return (STRATEGY_INVALID);
}

t_bench	ft_is_bench_flag(const char *arg)
{
	if (!arg)
		return (BENCH_INVALID);
	if (ft_strncmp(arg, "--bench", 8) == 0)
		return (BENCH);
	return (BENCH_INVALID);
}

static t_strategy	ft_select_strategy(t_strategy requested, double disorder)
{
	if (requested != STRATEGY_ADAPTIVE)
		return (requested);
	if (disorder < 0.2)
		return (STRATEGY_SIMPLE);
	if (disorder < 0.5)
		return (STRATEGY_MEDIUM);
	return (STRATEGY_COMPLEX);
}

void	ft_sort_stack(t_stack *a, t_stack *b, t_options *sort)
{
	double		disorder;
	t_strategy	strategy;
	int			use_small_sort;

	disorder = ft_disorder(a);
	strategy = ft_select_strategy(sort->strategy, disorder);
	use_small_sort = (a->size <= 5 && sort->strategy == STRATEGY_ADAPTIVE);
	if (use_small_sort && a->size > 3)
		strategy = STRATEGY_SIMPLE;
	if (disorder != 0.0)
	{
		if (a->size <= 3 || use_small_sort)
			ft_sort_small(a, b);
		else if (strategy == STRATEGY_SIMPLE)
			ft_simple_sort(a, b);
		else if (strategy == STRATEGY_MEDIUM)
			ft_sort_medium(a, b);
		else
			ft_sort_complex(a, b);
	}
	if (sort->bench == BENCH)
	{
		ft_print_disorder(disorder);
		ft_print_strategy(sort->strategy, strategy);
	}
}
