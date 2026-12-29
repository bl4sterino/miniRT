/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_pl_cy.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/03/20 13:52:32 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_parse_plane(t_tokens *t, t_builder *b)
{
	t_object	*o;
	t_plane		*v;

	o = ft_new_shape(b, object_type_plane);
	v = &o->object.as_plane;
	if (!ft_read_vec3(t, &v->position)
		|| !ft_read_vec3(t, &v->normal)
		|| !ft_read_material(t, &o->material))
		return (0);
	ft_normalize_vector(&v->normal);
	return (1);
}

int	ft_parse_cylinder(t_tokens *t, t_builder *b)
{
	t_object	*o;
	t_cylinder	*v;

	o = ft_new_shape(b, object_type_cylinder);
	v = &o->object.as_cylinder;
	if (!ft_read_vec3(t, &v->position)
		|| !ft_read_vec3(t, &v->normal)
		|| !ft_read_float(t, &v->diameter)
		|| !ft_read_float(t, &v->height)
		|| !ft_read_material(t, &o->material))
		return (0);
	ft_normalize_vector(&v->normal);
	*v = ft_get_processed_cylinder(*v);
	return (1);
}

t_cylinder	ft_get_processed_cylinder(t_cylinder cyl)
{
	cyl.top_center.v = cyl.position.v + cyl.normal.v * cyl.height;
	cyl.radius = cyl.diameter * 0.5f;
	return (cyl);
}
