/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_cone.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_cone	ft_get_processed_cone(t_cone cone)
{
	cone.radius = cone.diameter * 0.5f;
	cone.apex = ft_v3f_add(cone.position,
			ft_v3f_scale(cone.direction, cone.length));
	return (cone);
}

int	ft_parse_cone(t_tokens *t, t_builder *b)
{
	t_object	*o;
	t_cone		*v;

	o = ft_new_shape(b, object_type_cone);
	v = &o->object.as_cone;
	if (!ft_read_vec3(t, &v->position)
		|| !ft_read_vec3(t, &v->direction)
		|| !ft_read_float(t, &v->diameter)
		|| !ft_read_float(t, &v->length)
		|| !ft_read_material(t, &o->material))
		return (0);
	if (v->diameter <= EPSILON || v->length <= EPSILON)
		return (0);
	ft_normalize_vector(&v->direction);
	*v = ft_get_processed_cone(*v);
	return (1);
}
