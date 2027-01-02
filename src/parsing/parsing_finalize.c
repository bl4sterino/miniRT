/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_finalize.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static void	check_shapes(t_vector *v, int limit)
{
	size_t		i;
	t_object	*o;
	int			color;
	int			normal;

	i = 0;
	while (i < v->size)
	{
		o = ft_vec_at(v, i);
		color = o->material.color_tex;
		normal = o->material.normal_tex;
		if ((color && (color >= limit || color <= -limit))
			|| (normal && (normal >= limit || normal <= -limit)))
			ft_exit_str_fd(1, "Invalid texture index\n", 2);
		i++;
	}
}

static void	validate(t_builder *b)
{
	if (b->counts[object_type_ambient_light] != 1)
		ft_exit_str_fd(1, "Wrong number of Ambient Light\n", 2);
	if (b->counts[object_type_skybox] > 1)
		ft_exit_str_fd(1, "Too many skyboxes\n", 2);
	if (!b->cameras.size)
		ft_exit_str_fd(1, "No cameras\n", 2);
	check_shapes(&b->objects, b->textures.size);
	check_shapes(&b->planes, b->textures.size);
}

t_scene	*ft_finalize(t_builder *b)
{
	t_scene	*s;

	validate(b);
	s = ft_malloc_id(sizeof(*s), malloc_id_scene);
	ft_bzero(s, sizeof(*s));
	s->ambient_light = b->ambient;
	s->objects = b->objects.data;
	s->num_objects = b->objects.size;
	s->planes = b->planes.data;
	s->num_planes = b->planes.size;
	s->lights = b->lights.data;
	s->num_lights = b->lights.size;
	s->cameras = b->cameras.data;
	s->num_cameras = b->cameras.size;
	s->textures = b->textures.data;
	s->num_textures = b->textures.size;
	s->skybox_sphere.radius = 1.0f;
	if (b->counts[object_type_skybox])
		ft_load_sky(s, b->sky);
	s->bvh_node_capacity = ft_bvh_capacity(s->num_objects);
	if (s->bvh_node_capacity)
	{
		// The scene allocator retains the original pointer for cleanup.
		s->bvh_nodes = ft_malloc_id(sizeof(t_bvh_node)
				* s->bvh_node_capacity + 63, malloc_id_scene);
		s->bvh_nodes = (void *)(((uintptr_t)s->bvh_nodes + 63)
				& ~(uintptr_t)63);
	}
	return (s);
}
