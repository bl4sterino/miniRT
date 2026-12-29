/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_scene.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 15:36:43 by pberne            #+#    #+#             */
/*   Updated: 2026/08/28 22:20:25 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static void	ft_print_scene_counts(int *counts)
{
	if (counts[object_type_light] > 0)
		ft_printf("lights: %d\n", counts[object_type_light]);
	if (counts[object_type_sphere] > 0)
		ft_printf("spheres: %d\n", counts[object_type_sphere]);
	if (counts[object_type_cylinder] > 0)
		ft_printf("cylinders: %d\n", counts[object_type_cylinder]);
	if (counts[object_type_cone] > 0)
		ft_printf("cones: %d\n", counts[object_type_cone]);
	if (counts[object_type_quad] > 0)
		ft_printf("quads: %d\n", counts[object_type_quad]);
	if (counts[object_type_ellipsoid] > 0)
		ft_printf("ellipsoids: %d\n", counts[object_type_ellipsoid]);
	if (counts[object_type_triangle] > 0)
		ft_printf("triangles: %d\n", counts[object_type_triangle]);
	if (counts[object_type_texture_path] > 0)
		ft_printf("textures: %d\n", counts[object_type_texture_path]);
}

t_scene	*ft_parse_map(t_data *d, char *filename)
{
	t_builder	b;
	t_scene		*scene;
	int			fd;

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		ft_exit_str_fd(EXIT_FAILURE, "Failed to open map\n", 2);
	ft_init_builder(&b, d);
	ft_read_scene(fd, &b);
	close(fd);
	scene = ft_finalize(&b);
	ft_setup_emissive_objects(scene);
	ft_process_objects_bounds(scene);
	ft_print_scene_counts(b.counts);
	ft_printf("Parsing: %f\n", ft_clock_set_and_get(clock_loading));
	ft_clock_start(clock_loading);
	scene->bvh_root = ft_update_bvh(scene, 0, scene->num_objects);
	ft_printf("BVH: %f\n", ft_clock_set_and_get(clock_loading));
	d->target_ray_bounces = scene->ambient_light.ray_bounce;
	scene->render_ui = 1;
	return (scene);
}
