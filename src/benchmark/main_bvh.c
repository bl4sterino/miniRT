/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bvh.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 13:52:07 by pberne            #+#    #+#             */
/*   Updated: 2026/03/31 17:55:44 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "benchmark.h"
#include "rt.h"
#include <stdio.h>

t_v3f	*ft_get_vectors(unsigned int n)
{
	t_v3f			*vectors;
	unsigned int	i;

	vectors = ft_malloc(sizeof(t_v3f) * n);
	i = 0;
	while (i < n)
	{
		vectors[i] = ft_v3f_random();
		i++;
	}
	return (vectors);
}

// Scatter origins near different primitives to stress cache locality.
// Generate them before starting the timer, just like the ray directions.
static t_v3f	*ft_scatter_origins(t_scene *scene, unsigned int n)
{
	t_v3f			*origins;
	t_bounds		b;
	unsigned int	i;
	int				index;

	origins = ft_malloc(sizeof(t_v3f) * n);
	i = 0;
	while (i < n)
	{
		index = (int)(fast_rand_double() * scene->num_objects);
		b = scene->objects[index].bounds;
		origins[i] = b.center;
		origins[i].y = b.max.y + 1.0f;
		i++;
	}
	return (origins);
}

void	ft_bench_bvh(t_data *d, unsigned int n, int scatter)
{
	t_bench_bvh_context	c;
	t_v3f				*origins;

	c.vectors = ft_get_vectors(n);
	origins = NULL;
	if (scatter && d->scene->num_objects)
		origins = ft_scatter_origins(d->scene, n);
	c.i = 0;
	c.total = 0;
	c.total_hit = 0;
	c.ray.origin = d->scene->cameras[0].position;
	c.time = ft_get_real_time();
	while (c.i < n)
	{
		if (origins)
			c.ray.origin = origins[c.i];
		c.ray = ft_setup_ray_direction(c.ray, c.vectors[c.i], 1, 0);
		c.dist = ft_shoot_ray_against_objects(c.ray, FT_INFINITY, d->scene,
				&c.hit);
		if (c.dist < FT_INFINITY)
		{
			c.total += c.dist;
			c.total_hit += c.hit;
		}
		c.i++;
	}
	c.time = ft_get_real_time() - c.time;
	printf("total: %f\ntotalhit:%ld\n time: %f\n", c.total, c.total_hit,
		c.time);
	if (origins)
		ft_free(origins);
	ft_free(c.vectors);
}

int	main(int ac, char **av)
{
	t_data	d;

	ft_init_data(&d);
	if (ac != 2 && (ac != 3 || ft_strcmp(av[2], "--scatter")))
		return (ft_putstr_fd("Usage: bench_minirt map.rt [--scatter]\n", 2), 1);
	d.mlx = mlx_init();
	if (!d.mlx)
		ft_exit(MALLOC_FAILED);
	ft_clock_start(clock_loading);
	d.scene = ft_parse_map(&d, av[1]);
	printf("BVH nodes: %d x %zu bytes (%zu bytes reserved)\n",
		d.scene->bvh_node_count, sizeof(t_bvh_node),
		d.scene->bvh_node_capacity * sizeof(t_bvh_node));
	ft_bench_bvh(&d, 1000000, ac == 3);
	ft_exit(0);
}
