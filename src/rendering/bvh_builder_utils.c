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

static void	ft_build_children(t_bvh_task left, t_bvh_task right)
{
	pthread_t	thread;
	int			workers;

	workers = left.workers;
	if (workers > 1 && left.count >= BVH_THREAD_THRESHOLD
		&& right.count >= BVH_THREAD_THRESHOLD)
	{
		left.workers = ft_clampi((long)workers * left.count
				/ (left.count + right.count), 1, workers - 1);
		right.workers = workers - left.workers;
		if (pthread_create(&thread, NULL, ft_build_branch, &right) == 0)
		{
			ft_build_branch(&left);
			pthread_join(thread, NULL);
			return ;
		}
	}
	ft_build_branch(&left);
	ft_build_branch(&right);
}

// A subtree with n single-object leaves occupies exactly 2*n - 1 nodes.
// Assign disjoint preorder ranges before either child starts writing.
static void	ft_split_branch(t_bvh_task *task, t_bvh_node *node)
{
	t_bvh_task	left;
	t_bvh_task	right;

	left = *task;
	right = *task;
	left.count = ft_bvh_split(task);
	right.count -= left.count;
	right.refs += left.count;
	left.id = task->id + 1;
	right.id = task->id + 2 * left.count;
	node->left = left.id;
	node->right = right.id;
	task->nodes[left.id].parent = task->id;
	task->nodes[right.id].parent = task->id;
	ft_build_children(left, right);
	ft_pack_children(node, task->nodes[left.id].bounds,
		task->nodes[right.id].bounds);
}

static void	*ft_build_branch(void *arg)
{
	t_bvh_task	*task;
	t_bvh_node	*node;
	int			i;

	task = arg;
	node = &task->nodes[task->id];
	node->bounds = task->refs[0].bounds;
	if (task->count == 1)
	{
		node->num_obj = 1;
		node->start = task->refs[0].index;
		task->objects[node->start].bvh_leaf = task->id;
		node->left = -1;
		node->right = -1;
		return (NULL);
	}
	node->num_obj = 0;
	i = 0;
	while (++i < task->count)
		node->bounds = ft_combine_bounds(node->bounds, task->refs[i].bounds);
	ft_split_branch(task, node);
	return (NULL);
}

int	ft_update_bvh(t_scene *scene, int start, int branch_elements)
{
	t_bvh_task	task;
	int			i;

	scene->bvh_node_count = 0;
	if (branch_elements <= 0)
		return (-1);
	task.refs = ft_malloc(sizeof(t_bvh_ref) * branch_elements);
	task.nodes = scene->bvh_nodes;
	task.objects = scene->objects;
	task.nodes[0].parent = -1;
	task.id = 0;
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
	scene->bvh_node_count = 2 * branch_elements - 1;
	return (0);
}

// Both traversal paths need fresh bounds, including when a subtree shrinks.
void	ft_refit_bvh(t_scene *scene, int index)
{
	t_bvh_node	*node;
	t_bounds	left;
	t_bounds	right;

	node = &scene->bvh_nodes[scene->objects[index].bvh_leaf];
	node->bounds = scene->objects[index].bounds;
	while (node->parent != -1)
	{
		node = &scene->bvh_nodes[node->parent];
		left = scene->bvh_nodes[node->left].bounds;
		right = scene->bvh_nodes[node->right].bounds;
		ft_pack_children(node, left, right);
		node->bounds = ft_combine_bounds(left, right);
	}
}
