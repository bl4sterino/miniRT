/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bvh_ray.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 17:43:04 by pberne            #+#    #+#             */
/*   Updated: 2026/04/12 09:43:20 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt.h"
#include "bvh_quantized.h"

// Sort only this node's hits, farthest first so the nearest pops first.
static inline void	ft_push_children(t_bvh_context *c, const t_bvh_node *node,
		int mask, t_bvh_vec dist)
{
	int		base;
	int		i;
	int		lane;

	base = c->stack_ptr;
	while (mask)
	{
		lane = __builtin_ctz(mask);
		mask &= mask - 1;
		i = c->stack_ptr++;
		while (i > base && c->stack[i - 1].dist < dist[lane])
		{
			c->stack[i] = c->stack[i - 1];
			i--;
		}
		c->stack[i] = (t_bvh_entry){node->child[lane], dist[lane]};
	}
}

static inline void	ft_traverse(t_bvh_context *c, t_ray ray, t_scene *scene,
		float limit)
{
	t_bvh_node	*node;
	t_bvh_vec	dist;
	int			id;
	int			mask;

	c->best_dist = limit;
	c->best_index = -1;
	c->visited = 0;
	id = scene->bvh_root;
	if (id < 0)
		return ;
	c->stack_ptr = 0;
	while (1)
	{
		c->visited++;
		if (id < 0)
			ft_check_objects_collisions(ray, ~id, c, &scene->objects[~id]);
		else
		{
			node = &scene->bvh_nodes[id];
			mask = ft_intersect_quantized(ray, node, c->best_dist, &dist);
			if (mask && !(mask & (mask - 1)))
			{
				id = node->child[__builtin_ctz(mask)];
				continue ;
			}
			ft_push_children(c, node, mask, dist);
		}
		while (c->stack_ptr && c->stack[c->stack_ptr - 1].dist >= c->best_dist)
			c->stack_ptr--;
		if (!c->stack_ptr)
			return ;
		id = c->stack[--c->stack_ptr].id;
	}
}

float	ft_shoot_ray_against_objects(t_ray ray, float max_dist, t_scene *scene,
		int *hit)
{
	t_bvh_context	c;

	ft_traverse(&c, ray, scene, max_dist);
	if (c.best_dist < max_dist)
		*hit = c.best_index;
	return (c.best_dist);
}

t_v3f	ft_shoot_ray_bvh_debug(t_ray ray, t_scene *scene)
{
	t_bvh_context	c;
	float			shade;

	ft_traverse(&c, ray, scene, FT_INFINITY);
	shade = fminf(c.visited / 128.0f, 1.0f);
	return (v3f(shade, shade, shade));
}

float	ft_shoot_ray_against_planes(t_ray ray, float max_dist, t_scene *scene,
		int *hit)
{
	float	dist;
	int		best_index;
	float	best_dist;
	int		i;

	best_dist = max_dist;
	i = 0;
	best_index = -1;
	while (i < scene->num_planes)
	{
		dist = ft_plane_collision(ray, scene->planes[i].object.as_plane);
		if (dist < best_dist)
		{
			best_index = i;
			best_dist = dist;
		}
		i++;
	}
	if (best_dist < FT_INFINITY)
		*hit = -(best_index + 1);
	return (best_dist);
}

float	ft_shoot_ray(t_ray ray, t_scene *scene, int *hit)
{
	float	plane_dist;
	float	distance;

	plane_dist = ft_shoot_ray_against_planes(ray, FT_INFINITY, scene, hit);
	distance = ft_shoot_ray_against_objects(ray, plane_dist, scene, hit);
	if (plane_dist <= distance && plane_dist != FT_INFINITY)
		return (plane_dist);
	return (distance);
}
