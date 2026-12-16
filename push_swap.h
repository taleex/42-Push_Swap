/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: username <username@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:27:44 by jorgferr          #+#    #+#             */
/*   Updated: 2026/11/28 16:14:04 by username         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "ft_printf/ft_printf.h"
# include "ft_printf/libft/libft.h"
# include <stdlib.h>
# include <limits.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stats
{
	size_t	total;
	size_t	sa;
	size_t	sb;
	size_t	ss;
	size_t	pa;
	size_t	pb;
	size_t	ra;
	size_t	rb;
	size_t	rr;
	size_t	rra;
	size_t	rrb;
	size_t	rrr;
}	t_stats;

typedef struct s_stack
{
	t_node	*bottom;
	t_node	*top;
	int		size;
	t_stats	*stats;
}	t_stack;

typedef enum e_strategy
{
	STRATEGY_INVALID,
	STRATEGY_SIMPLE,
	STRATEGY_MEDIUM,
	STRATEGY_COMPLEX,
	STRATEGY_ADAPTIVE
}	t_strategy;

typedef enum e_bench
{
	BENCH_INVALID,
	BENCH
}	t_bench;

typedef struct s_options
{
	t_strategy	strategy;
	t_bench		bench;
	int			first_number;
}	t_options;


void		ft_parse_args(int argc, char **argv, t_options *options);


int			ft_stack_build(t_stack *stack, char **numbers);


t_strategy	ft_parse_strategy(const char *arg);
t_strategy	ft_select_strategy(t_strategy requested, double disorder);
void		ft_sort_stack(t_stack *a, t_stack *b, t_options *sort);


t_bench		ft_is_bench_flag(const char *arg);

void		ft_init_stats(t_stats *bench);

void		ft_putsize_fd(size_t size, int fd);
void		ft_print_counter(char *text, size_t value);
void		ft_print_stats(t_stats *stats);
void		ft_print_disorder(double disorder);
void		ft_print_strategy(t_strategy requested, t_strategy selected);


void		ft_error_exit(void);
int			ft_is_integer_format(const char *str);
int			ft_is_integer_range(const char *str);
int			ft_has_duplicates(char **numbers);


void		ft_stack_init(t_stack *stack, t_stats *stats);
t_node		*ft_node_new(int value);
void		ft_stack_add_back(t_stack *stack, t_node *node);
void		ft_stack_clear(t_stack *stack);

double		ft_disorder(t_stack *stack);
void		ft_index_stack(t_stack *stack);


void		ft_simple_sort(t_stack *a, t_stack *b);
void		ft_sort_medium(t_stack *a, t_stack *b);
void		ft_sort_complex(t_stack *a, t_stack *b);

int			ft_rotation_cost(int position, int size);
int			ft_pair_cost(int first_pos, int second_pos, int size);
int			ft_index_position(t_stack *stack, int target);
int			ft_prefer_second(t_stack *b);
void		ft_bring_min_top(t_stack *a);
void		ft_sort_small(t_stack *a, t_stack *b);

void		ft_swap_top(t_stack *stack);
void		ft_sa(t_stack *a);
void		ft_sb(t_stack *b);
void		ft_ss(t_stack *a, t_stack *b);
void		ft_pa(t_stack *a, t_stack *b);
void		ft_pb(t_stack *a, t_stack *b);
void		ft_ra(t_stack *a);
void		ft_rb(t_stack *b);
void		ft_rr(t_stack *a, t_stack *b);
void		ft_rra(t_stack *a);
void		ft_rrb(t_stack *b);
void		ft_rrr(t_stack *a, t_stack *b);
#endif
