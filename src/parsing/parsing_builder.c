/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_builder.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	ft_init_builder(t_builder *b, t_data *app)
{
	ft_bzero(b, sizeof(*b));
	b->app = app;
	ft_vec_init(&b->objects, sizeof(t_object), malloc_id_scene);
	ft_vec_init(&b->planes, sizeof(t_object), malloc_id_scene);
	ft_vec_init(&b->lights, sizeof(t_light), malloc_id_scene);
	ft_vec_init(&b->cameras, sizeof(t_camera), malloc_id_scene);
	ft_vec_init(&b->textures, sizeof(t_texture), malloc_id_scene);
}

t_object	*ft_new_shape(t_builder *b, t_object_type type)
{
	t_object	*o;

	if (b->objects.size >= INT_MAX / 2 || b->planes.size >= INT_MAX)
		ft_exit_str_fd(1, "Too many objects\n", 2);
	if (type == object_type_plane)
		o = ft_vec_push(&b->planes);
	else
		o = ft_vec_push(&b->objects);
	o->type = type;
	b->counts[type]++;
	return (o);
}
