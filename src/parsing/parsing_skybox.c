/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_skybox.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 10:54:06 by pberne            #+#    #+#             */
/*   Updated: 2026/04/04 15:23:11 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_parse_skybox(t_tokens *t, t_builder *b)
{
	b->counts[object_type_skybox]++;
	return (ft_read_int(t, &b->sky.color)
		&& ft_read_int(t, &b->sky.luminance));
}

void	ft_load_sky(t_scene *s, t_skybox sky)
{
	if (sky.color < 2 || sky.color >= s->num_textures
		|| sky.luminance < 2 || sky.luminance >= s->num_textures)
		ft_exit_str_fd(1, "Skybox texture is out of range\n", 2);
	ft_create_hdr_tex(&s->skybox_tex, &s->textures[sky.color],
		&s->textures[sky.luminance]);
}
