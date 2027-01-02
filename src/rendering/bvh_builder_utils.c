/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bvh_builder_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 17:16:18 by pberne            #+#    #+#             */
/*   Updated: 2026/04/12 10:01:40 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt.h"
#include <unistd.h>

#define BVH_THREAD_THRESHOLD 32768

static void	*ft_build_branch(void *arg);

static t_bounds	ft_range_bounds(t_bvh_task *task)
{
	t_bounds	b;
	int			i;

	b = task->refs[0].bounds;
	i = 0;
	while (++i < task->count)
		b = ft_combine_bounds(b, task->refs[i].bounds);
	return (b);
}

// Split the first range in place, leaving a singleton as one lane.
static void	*ft_split_pair(void *arg)
{
	t_bvh_task	*pair;
	int			left;

	pair = arg;
	if (pair->count == 1)
		return (NULL);
	pair->bounds = ft_range_bounds(pair);
	left = ft_bvh_split(pair);
	pair[1] = pair[0];
	pair[0].count = left;
	pair[1].count -= left;
	pair[1].refs += left;
	return (NULL);
}

// Collapse two binary SAH levels. The second level can run concurrently
// because the first split already determines each half's lane count.
static int	ft_split_four(t_bvh_task *task, t_bvh_task *child)
{
	pthread_t	thread;
	int			right;
	int			n;

	child[0] = *task;
	if (task->count == 1)
		return (1);
	ft_split_pair(child);
	task->bounds = child[0].bounds;
	right = 1 + (child[0].count > 1);
	n = right + 1 + (child[1].count > 1);
	child[right] = child[1];
	if (task->workers > 1 && child[0].count >= BVH_THREAD_THRESHOLD
		&& child[right].count >= BVH_THREAD_THRESHOLD
		&& !pthread_create(&thread, NULL, ft_split_pair, child + right))
	{
		ft_split_pair(child);
		pthread_join(thread, NULL);
	}
	else
	{
		ft_split_pair(child);
		ft_split_pair(child + right);
	}
	return (n);
}

// Expand each non-singleton once more, backwards to avoid overwriting
// the four source ranges while making room for the eight outputs.
static int	ft_split_eight(t_bvh_task *child, int n)
{
	int	i;
	int	end;
	int	total;

	total = n;
	i = -1;
	while (++i < n)
		total += (child[i].count > 1);
	end = total;
	while (n--)
	{
		end -= 1 + (child[n].count > 1);
		child[end] = child[n];
		ft_split_pair(child + end);
	}
	return (total);
}

// Reserve a disjoint range only for concurrent builds. Serial siblings
// follow the actual nodes used by their predecessors.
static void	ft_build_children(t_bvh_task *task, t_bvh_task *child, int n)
{
	pthread_t	threads[BVH_WIDTH];
	int			running;
	int			next;
	int			i;
	int			workers;

	running = 0;
	next = task->id + 1;
	workers = task->workers;
	i = -1;
	while (++i < n)
	{
		if (child[i].count == 1)
			continue ;
		child[i].id = next;
		child[i].depth++;
		task->nodes[next].parent = task->id;
		task->nodes[task->id].child[i] = next;
		child[i].workers = workers;
		if (workers > 1 && child[i].count >= BVH_THREAD_THRESHOLD && i + 1 < n)
		{
			child[i].workers = ft_clampi((long)task->workers * child[i].count
					/ task->count, 1, workers - 1);
			if (!pthread_create(&threads[running], NULL, ft_build_branch, &child[i]))
			{
				running++;
				workers -= child[i].workers;
				next += ft_bvh_capacity(child[i].count);
				continue ;
			}
		}
		ft_build_branch(&child[i]);
		next += child[i].span;
	}
	task->span = next - task->id;
	while (running)
		pthread_join(threads[--running], NULL);
}

static void	*ft_build_branch(void *arg)
{
	t_bvh_task	*task;
	t_bvh_task	child[BVH_WIDTH];
	t_bounds	lanes[BVH_WIDTH];
	t_bvh_node	*node;
	int			n;
	int			i;

	task = arg;
	node = &task->nodes[task->id];
	n = ft_split_four(task, child);
	n = ft_split_eight(child, n);
	node->mask = (1 << n) - 1;
	ft_build_children(task, child, n);
	task->used = 1;
	i = -1;
	while (++i < n)
	{
		if (child[i].count == 1)
		{
			node->child[i] = ~child[i].refs->index;
			task->objects[child[i].refs->index].bvh_leaf = task->id;
			child[i].bounds = child[i].refs->bounds;
		}
		else
			task->used += child[i].used;
		lanes[i] = child[i].bounds;
	}
	ft_quantize_node(node, lanes);
	return (NULL);
}

int	ft_update_bvh(t_scene *scene, int start, int branch_elements)
{
	t_bvh_task	task;
	int			i;

	scene->bvh_node_count = 0;
	if (branch_elements <= 0)
		return (-1);
	task = (t_bvh_task){0};
	task.refs = ft_malloc(sizeof(t_bvh_ref) * branch_elements);
	task.nodes = scene->bvh_nodes;
	task.objects = scene->objects;
	task.nodes[0].parent = -1;
	task.count = branch_elements;
	task.workers = sysconf(_SC_NPROCESSORS_ONLN);
	i = -1;
	while (++i < branch_elements)
	{
		task.refs[i].bounds = scene->objects[start + i].bounds;
		task.refs[i].index = start + i;
	}
	ft_build_branch(&task);
	ft_free(task.refs);
	scene->bvh_node_count = task.used;
	return (0);
}
