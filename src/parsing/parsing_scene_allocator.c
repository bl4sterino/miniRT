/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_scene_allocator.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 20:22:05 by pberne            #+#    #+#             */
/*   Updated: 2026/08/28 22:20:40 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt.h"

void	ft_allocate_textures(t_scene *scene, int *counts)
{
	scene->num_textures = counts[object_type_texture_path];
	if (scene->num_textures == 0)
		return ;
	scene->num_textures += 2;
	scene->textures = ft_malloc(sizeof(t_texture) * scene->num_textures);
	ft_bzero(scene->textures, sizeof(t_texture) * scene->num_textures);
}

void	ft_allocate_scene_data(t_scene *scene, int *counts)
{
	ft_allocate_textures(scene, counts);
	scene->planes = ft_malloc_id(sizeof(t_object) * counts[object_type_plane],
			malloc_id_scene);
	scene->num_planes = counts[object_type_plane];
	scene->lights = ft_malloc_id(sizeof(t_light) * counts[object_type_light],
			malloc_id_scene);
	scene->num_lights = counts[object_type_light];
	scene->num_objects = counts[object_type_sphere]
		+ counts[object_type_cylinder] + counts[object_type_cone]
		+ counts[object_type_quad] + counts[object_type_triangle]
		+ counts[object_type_ellipsoid];
	scene->objects = ft_malloc_id(sizeof(t_object) * scene->num_objects,
			malloc_id_scene);
	scene->raw_objects = ft_malloc_id(sizeof(t_object) * scene->num_objects,
			malloc_id_scene);
	scene->bvh_node_capacity = scene->num_objects * 2;
	scene->bvh_nodes = ft_malloc_id(sizeof(t_bvh_node)
			* scene->bvh_node_capacity, malloc_id_scene);
	scene->bvh_node_count = 0;
}
