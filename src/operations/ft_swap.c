/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_swap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorgferr <jorgferr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:26:22 by jorgferr          #+#    #+#             */
/*   Updated: 2026/12/16 13:45:27 by jorgferr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

static void	ft_swap_top(t_stack *stack)
{
	t_node	*first;
	t_node	*second;

	if (!stack || stack->size < 2)
		return ;
	first = stack->top;
	second = first->next;
	first->next = second->next;
	if (first->next)
		first->next->prev = first;
	else
		stack->bottom = first;
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	stack->top = second;
}

void	ft_sa(t_stack *a)
{
	ft_swap_top(a);
	ft_printf("sa\n");
	a->stats->total++;
	a->stats->sa++;
}

void	ft_sb(t_stack *b)
{
	ft_swap_top(b);
	ft_printf("sb\n");
	b->stats->total++;
	b->stats->sb++;
}

void	ft_ss(t_stack *a, t_stack *b)
{
	ft_swap_top(a);
	ft_swap_top(b);
	ft_printf("ss\n");
	a->stats->total++;
	b->stats->ss++;
}
