/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_t.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 17:33:23 by pberne            #+#    #+#             */
/*   Updated: 2026/04/10 20:48:11 by tpotier          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_triangle	ft_get_processed_triangle(t_triangle tri)
{
	t_v3f	center;
	t_v3f	ab;
	t_v3f	ac;

	center = ft_v3f_add(tri.points[0], tri.points[1]);
	center = ft_v3f_add(center, tri.points[2]);
	tri.position = ft_v3f_scale(center, 1.0f / 3.0f);
	ab = ft_v3f_sub(tri.points[1], tri.points[0]);
	ac = ft_v3f_sub(tri.points[2], tri.points[0]);
	tri.normal = ft_v3f_normalize(ft_v3f_cross(ac, ab));
	if (tri.normals[0].x == 0.0 && tri.normals[0].y == 0.0
		&& tri.normals[0].z == 0.0 && tri.normals[1].x == 0.0
		&& tri.normals[1].y == 0.0 && tri.normals[1].z == 0.0
		&& tri.normals[2].x == 0.0 && tri.normals[2].y == 0.0
		&& tri.normals[2].z == 0.0)
	{
		tri.normals[0] = tri.normal;
		tri.normals[1] = tri.normal;
		tri.normals[2] = tri.normal;
	}
	return (tri);
}

int	ft_parse_triangle(t_tokens *t, t_builder *b)
{
	t_object	*o;
	t_triangle	*v;

	o = ft_new_shape(b, object_type_triangle);
	v = &o->object.as_triangle;
	if (!ft_read_vec3(t, &v->points[0])
		|| !ft_read_vec3(t, &v->points[1])
		|| !ft_read_vec3(t, &v->points[2])
		|| !ft_read_material(t, &o->material))
		return (0);
	*v = ft_get_processed_triangle(*v);
	return (1);
}
