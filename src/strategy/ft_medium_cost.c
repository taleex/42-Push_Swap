/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_medium_cost.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luisdos <luisdos@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:25:51 by luisdos           #+#    #+#             */
/*   Updated: 2026/12/02 20:25:51 by luisdos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

static int	ft_rotation_cost(int position, int size)
{
	if (position <= size / 2)
		return (position);
	else
		return (size - position);
}

static int	ft_pair_cost(int first_pos, int second_pos, int size)
{
	int	cost;
	int	new_pos;

	cost = ft_rotation_cost(first_pos, size);
	new_pos = second_pos - first_pos;
	if (new_pos < 0)
		new_pos = new_pos + size;
	new_pos = new_pos - 1;
	cost = cost + ft_rotation_cost(new_pos, size - 1);
	return (cost + 2);
}

static int	ft_index_position(t_stack *stack, int target)
{
	t_node	*node;
	int		position;

	node = stack->top;
	position = 0;
	while (node)
	{
		if (node->index == target)
			return (position);
		node = node->next;
		position++;
	}
	return (-1);
}

int	ft_prefer_second(t_stack *b)
{
	int	max_pos;
	int	second_pos;
	int	normal_cost;
	int	reverse_cost;

	if (b->size < 2)
		return (0);
	max_pos = ft_index_position(b, b->size - 1);
	second_pos = ft_index_position(b, b->size - 2);
	normal_cost = ft_pair_cost(max_pos, second_pos, b->size);
	reverse_cost = ft_pair_cost(second_pos, max_pos, b->size) + 1;
	if (reverse_cost < normal_cost)
		return (1);
	return (0);
}
