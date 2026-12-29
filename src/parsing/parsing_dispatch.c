/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_dispatch.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_has_token(t_tokens *t)
{
	while (ft_is_separator(*t->cursor))
		t->cursor++;
	return (*t->cursor != 0);
}

char	*ft_next_token(t_tokens *t)
{
	char	*start;

	if (!ft_has_token(t))
		return (NULL);
	start = t->cursor;
	while (*t->cursor && !ft_is_separator(*t->cursor))
		t->cursor++;
	if (*t->cursor)
		*t->cursor++ = 0;
	return (start);
}

int	ft_parse_line(char *line, t_builder *b)
{
	static const t_parser_entry	parsers[] = {
	{"A", ft_parse_ambient}, {"C", ft_parse_camera},
	{"L", ft_parse_light}, {"sp", ft_parse_sphere},
	{"pl", ft_parse_plane}, {"cy", ft_parse_cylinder},
	{"co", ft_parse_cone}, {"q", ft_parse_quad},
	{"t", ft_parse_triangle}, {"el", ft_parse_ellipsoid},
	{"tex", ft_parse_texture}, {"sky", ft_parse_skybox},
	{"obj", ft_parse_mesh}, {NULL, NULL}};
	t_tokens					t;
	char						*tag;
	int							i;

	t.cursor = line;
	tag = ft_next_token(&t);
	if (!tag)
		return (1);
	i = 0;
	while (parsers[i].tag && ft_strcmp(tag, parsers[i].tag))
		i++;
	return (parsers[i].parse && parsers[i].parse(&t, b));
}
