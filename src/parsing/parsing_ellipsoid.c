/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_ellipsoid.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/03/21 16:17:32 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_ellipsoid	ft_get_processed_ellipsoid(t_ellipsoid el)
{
	el.inv_r2.x = 1.0f / (el.radii.x * el.radii.x);
	el.inv_r2.y = 1.0f / (el.radii.y * el.radii.y);
	el.inv_r2.z = 1.0f / (el.radii.z * el.radii.z);
	return (el);
}

int	ft_parse_ellipsoid(t_tokens *t, t_builder *b)
{
	t_object	*o;
	t_ellipsoid	*v;

	o = ft_new_shape(b, object_type_ellipsoid);
	v = &o->object.as_ellipsoid;
	if (!ft_read_vec3(t, &v->position)
		|| !ft_read_vec3(t, &v->radii)
		|| !ft_read_material(t, &o->material))
		return (0);
	*v = ft_get_processed_ellipsoid(*v);
	return (1);
}
