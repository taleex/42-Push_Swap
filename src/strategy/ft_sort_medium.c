/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sort_medium.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorgferr <jorgferr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 11:33:31 by username          #+#    #+#             */
/*   Updated: 2026/12/15 11:08:45 by jorgferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

static void	ft_push_chunk(t_stack *a, t_stack *b, int start, int end)
{
	int	remaining;
	int	middle;

	remaining = end - start;
	middle = start + (end - start) / 2;
	while (remaining > 0)
	{
		if (a->top->index >= start && a->top->index < end)
		{
			ft_pb(a, b);
			remaining--;
			if (b->size > 1 && b->top->index < middle)
				ft_rb(b);
		}
		else
			ft_ra(a);
	}
}

static void	ft_bring_top_index(t_stack *b, int target)
{
	t_node	*node;
	int		i;

	node = b->top;
	i = 0;
	while (node->index != target)
	{
		node = node->next;
		i++;
	}
	if (i > b->size / 2)
		i = i - (b->size);
	while (i > 0)
	{
		ft_rb(b);
		i--;
	}
	while (i < 0)
	{
		ft_rrb(b);
		i++;
	}
}

static void	ft_push_back(t_stack *a, t_stack *b)
{
	int	target;

	while (b->size > 0)
	{
		target = b->size - 1;
		if (ft_prefer_second(b))
		{
			ft_bring_top_index(b, target - 1);
			ft_pa(a, b);
			ft_bring_top_index(b, target);
			ft_pa(a, b);
			ft_sa(a);
		}
		else
		{
			ft_bring_top_index(b, target);
			ft_pa(a, b);
		}
	}
}

void	ft_sort_medium(t_stack *a, t_stack *b)
{
	int	size;
	int	start;
	int	end;
	int	chunk_size;

	if (!a || !b || a->size < 2)
		return ;
	size = a->size;
	chunk_size = 1;
	while (chunk_size <= size / chunk_size)
		chunk_size++;
	chunk_size--;
	chunk_size = chunk_size * 3;
	start = 0;
	ft_index_stack(a);
	while (start < size)
	{
		end = start + chunk_size;
		if (end > size)
			end = size;
		ft_push_chunk(a, b, start, end);
		start = end;
	}
	ft_push_back(a, b);
}
