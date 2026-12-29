/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_material.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/19 14:56:36 by pberne            #+#    #+#             */
/*   Updated: 2026/03/23 19:06:49 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_read_color(t_tokens *t, t_v3f *out)
{
	if (!ft_read_vec3(t, out)
		|| out->x < 0 || out->x > 255
		|| out->y < 0 || out->y > 255
		|| out->z < 0 || out->z > 255)
		return (0);
	out->x /= 255.0f;
	out->y /= 255.0f;
	out->z /= 255.0f;
	return (1);
}

int	ft_read_material(t_tokens *t, t_material *m)
{
	return (ft_read_color(t, &m->color)
		&& ft_read_float(t, &m->diffusion)
		&& ft_read_float(t, &m->reflectiveness)
		&& ft_read_float(t, &m->emission)
		&& ft_read_float(t, &m->refraction)
		&& ft_read_int(t, &m->color_tex)
		&& ft_read_int(t, &m->normal_tex));
}
