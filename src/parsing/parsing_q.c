/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_q.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/03/25 16:22:45 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_quad	ft_get_processed_quad(t_quad quad)
{
	t_v3f	helper;

	quad.normal = ft_v3f_normalize(quad.normal);
	if (fabsf(quad.normal.y) > 0.9f)
		helper = (t_v3f){{0.0f, 0.0f, 1.0f}};
	else
		helper = (t_v3f){{0.0f, -1.0f, 0.0f}};
	quad.u_axis = ft_v3f_normalize(ft_v3f_cross(helper, quad.normal));
	quad.v_axis = ft_v3f_cross(quad.normal, quad.u_axis);
	return (quad);
}

int	ft_parse_quad(t_tokens *t, t_builder *b)
{
	t_object	*o;
	t_quad		*v;

	o = ft_new_shape(b, object_type_quad);
	v = &o->object.as_quad;
	if (!ft_read_vec3(t, &v->position)
		|| !ft_read_vec3(t, &v->normal)
		|| !ft_read_float(t, &v->size.x)
		|| !ft_read_float(t, &v->size.y)
		|| !ft_read_material(t, &o->material))
		return (0);
	*v = ft_get_processed_quad(*v);
	return (1);
}
