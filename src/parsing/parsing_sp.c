/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_sp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_parse_sphere(t_tokens *t, t_builder *b)
{
	t_object	*o;
	t_sphere	*v;

	o = ft_new_shape(b, object_type_sphere);
	v = &o->object.as_sphere;
	if (!ft_read_vec3(t, &v->position)
		|| !ft_read_float(t, &v->radius)
		|| !ft_read_material(t, &o->material))
		return (0);
	return (1);
}
