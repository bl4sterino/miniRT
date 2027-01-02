/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bvh_builder.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 17:16:18 by pberne            #+#    #+#             */
/*   Updated: 2026/04/12 11:09:38 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "math.h"
#include "rt.h"

// Computes a Split on a specific axis by pushing items into N bins and
// comparing their SAH
static void	ft_find_best_split_binned(t_bvh_ref *objs, t_v2i count_axis,
		t_bounds parent, t_bvh_best_context *best)
{
	t_find_best_split_context	c;

	c.min_p = parent.min.v[count_axis.y];
	c.max_p = parent.max.v[count_axis.y];
	c.range = c.max_p - c.min_p;
	if (c.range < EPSILON)
		return ;
	ft_fill_bins(&c, objs, count_axis.y, count_axis.x);
	ft_get_right_merged_bins(&c);
	ft_compare_merged_bins(&c, best, count_axis.y);
}

static int	ft_midpoint_split(t_bvh_task *task, t_bvh_node *node)
{
	float	mid;
	int		axis;
	int		left;

	axis = ft_get_longest_bounds_axis(node->bounds);
	node->split_axis = axis;
	mid = (node->bounds.min.v[axis] + node->bounds.max.v[axis]) * 0.5f;
	left = ft_partition_by_val(task->refs, task->count, axis, mid);
	if (left <= 0 || left >= task->count)
		return (task->count / 2);
	return (left);
}

int	ft_bvh_split(t_bvh_task *task)
{
	t_bvh_best_context	best;
	t_bvh_node			*node;
	int					axis;
	int					left;

	node = &task->nodes[task->id];
	if (task->count == 2)
		return (ft_midpoint_split(task, node));
	best.surface = FT_INFINITY;
	best.axis = -1;
	axis = -1;
	while (++axis < 3)
		ft_find_best_split_binned(task->refs, (t_v2i){task->count, axis},
			node->bounds, &best);
	if (best.axis < 0)
		return (ft_midpoint_split(task, node));
	node->split_axis = best.axis;
	left = ft_partition_by_val(task->refs, task->count, best.axis,
			best.split_val);
	if (left <= 0 || left >= task->count)
		return (ft_midpoint_split(task, node));
	return (left);
}
