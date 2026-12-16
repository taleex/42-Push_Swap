/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sort_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorgferr <jorgferr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:49:32 by username          #+#    #+#             */
/*   Updated: 2026/12/16 13:13:14 by jorgferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

void	ft_index_stack(t_stack *stack)
{
	t_node	*node;
	t_node	*cmp;
	int		rank;

	node = stack->top;
	while (node)
	{
		rank = 0;
		cmp = stack->top;
		while (cmp)
		{
			if (cmp->value < node->value)
				rank++;
			cmp = cmp->next;
		}
		node->index = rank;
		node = node->next;
	}
}

void	ft_bring_min_top(t_stack *a)
{
	t_node	*node;
	t_node	*min;
	int		i;
	int		min_pos;

	i = 0;
	min_pos = 0;
	node = a->top;
	min = a->top;
	while (node)
	{
		if (node->value < min->value)
		{
			min = node;
			min_pos = i;
		}
		node = node->next;
		i++;
	}
	if (min_pos <= a->size / 2)
		while (a->top != min)
			ft_ra(a);
	else
		while (a->top != min)
			ft_rra(a);
}
