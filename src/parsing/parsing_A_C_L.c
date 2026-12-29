/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_A_C_L.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/04/12 19:40:15 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_parse_ambient(t_tokens *t, t_builder *b)
{
	t_ambient_light	*a;

	a = &b->ambient;
	b->counts[object_type_ambient_light]++;
	if (!ft_read_float(t, &a->intensity)
		|| a->intensity < 0.0f || a->intensity > 1.0f
		|| !ft_read_color(t, &a->color)
		|| !ft_read_float(t, &a->fog_density)
		|| !ft_read_int(t, &a->ray_bounce))
		return (0);
	a->rgb_int_color = ft_v3f_to_int_color(ft_v3f_scale(a->color,
				a->intensity));
	return (1);
}

int	ft_parse_camera(t_tokens *t, t_builder *b)
{
	t_camera	*c;

	if (b->cameras.size >= 65025)
		return (0);
	c = ft_vec_push(&b->cameras);
	if (!ft_read_vec3(t, &c->position) || !ft_read_vec3(t, &c->direction)
		|| !ft_read_float(t, &c->fov) || !ft_read_int(t, &c->dof)
		|| !ft_read_float(t, &c->aperture)
		|| !ft_read_float(t, &c->focus_distance))
		return (0);
	c->stereo_offset = -5.0f;
	c->stereo_space = DEFAULT_STEREO_HALF_SPACE;
	c->render_mode = RENDER_DEFAULT;
	ft_normalize_vector(&c->direction);
	ft_camera_axes(c);
	return (1);
}

int	ft_parse_light(t_tokens *t, t_builder *b)
{
	t_light	*l;

	if (b->lights.size >= INT_MAX)
		return (0);
	l = ft_vec_push(&b->lights);
	if (!ft_read_vec3(t, &l->position) || !ft_read_float(t, &l->intensity)
		|| !ft_read_color(t, &l->color))
		return (0);
	l->color = ft_v3f_scale(l->color, l->intensity);
	b->counts[object_type_light]++;
	return (1);
}
