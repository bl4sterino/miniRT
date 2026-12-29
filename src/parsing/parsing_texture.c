/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_texture.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 15:37:21 by pberne            #+#    #+#             */
/*   Updated: 2026/04/13 15:21:11 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_parse_texture(t_tokens *t, t_builder *b)
{
	char		*path;
	t_texture	*tex;
	int			unused;

	path = ft_next_token(t);
	if (!path || ft_has_token(t) || b->textures.size >= INT_MAX)
		return (0);
	if (!b->textures.size)
	{
		ft_vec_push(&b->textures);
		ft_vec_push(&b->textures);
	}
	tex = ft_vec_push(&b->textures);
	tex->ptr = mlx_xpm_file_to_image(b->app->mlx, path, &tex->width,
			&tex->height);
	if (!tex->ptr)
	{
		ft_putstr_fd("Cannot load texture: ", 2);
		ft_putstr_fd(path, 2);
		ft_exit_str_fd(1, "\n", 2);
	}
	tex->pixels = (int *)mlx_get_data_addr(tex->ptr, &unused, &unused, &unused);
	ft_add_exit(tex->ptr, ft_exit_destroy_image);
	b->counts[object_type_texture_path]++;
	return (1);
}

int	ft_parse_mesh(t_tokens *t, t_builder *b)
{
	char		*path;
	t_material	mat;

	path = ft_next_token(t);
	if (!path)
		return (0);
	ft_bzero(&mat, sizeof(mat));
	if (ft_has_token(t))
	{
		if (!ft_read_material(t, &mat) || ft_has_token(t)
			|| mat.diffusion < 0 || mat.diffusion > 1
			|| mat.reflectiveness < 0 || mat.reflectiveness > 1)
			return (0);
	}
	ft_parse_obj(path, b, mat);
	return (1);
}
