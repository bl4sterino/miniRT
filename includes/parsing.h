/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "rt.h"
# include "rt_vector.h"
# include <limits.h>

typedef struct s_tokens
{
	char	*cursor;
}	t_tokens;

typedef struct s_builder
{
	t_data			*app;
	t_vector		objects;
	t_vector		planes;
	t_vector		cameras;
	t_vector		lights;
	t_vector		textures;
	t_ambient_light	ambient;
	t_skybox		sky;
	int				counts[OBJECT_TYPE_COUNT];
}	t_builder;

typedef struct s_parser_entry
{
	char	*tag;
	int		(*parse)(t_tokens *, t_builder *);
}	t_parser_entry;

void		ft_read_scene(int fd, t_builder *b);
int			ft_parse_line(char *line, t_builder *b);
void		ft_parsing_error_on_line(int n);
int			ft_has_token(t_tokens *t);
char		*ft_next_token(t_tokens *t);
int			ft_read_float(t_tokens *t, float *out);
int			ft_read_int(t_tokens *t, int *out);
int			ft_read_vec3(t_tokens *t, t_v3f *out);
int			ft_read_color(t_tokens *t, t_v3f *out);
int			ft_read_material(t_tokens *t, t_material *m);
void		ft_init_builder(t_builder *b, t_data *app);
t_object	*ft_new_shape(t_builder *b, t_object_type type);
t_scene		*ft_finalize(t_builder *b);
void		ft_normalize_vector(t_v3f *v);
void		ft_load_sky(t_scene *s, t_skybox sky);
void		ft_create_hdr_tex(t_texture *out, t_texture *color,
				t_texture *lum);
void		ft_parse_obj(char *path, t_builder *b, t_material mat);

int			ft_parse_ambient(t_tokens *t, t_builder *b);
int			ft_parse_camera(t_tokens *t, t_builder *b);
int			ft_parse_light(t_tokens *t, t_builder *b);
int			ft_parse_sphere(t_tokens *t, t_builder *b);
int			ft_parse_plane(t_tokens *t, t_builder *b);
int			ft_parse_cylinder(t_tokens *t, t_builder *b);
int			ft_parse_cone(t_tokens *t, t_builder *b);
int			ft_parse_quad(t_tokens *t, t_builder *b);
int			ft_parse_triangle(t_tokens *t, t_builder *b);
int			ft_parse_ellipsoid(t_tokens *t, t_builder *b);
int			ft_parse_texture(t_tokens *t, t_builder *b);
int			ft_parse_skybox(t_tokens *t, t_builder *b);
int			ft_parse_mesh(t_tokens *t, t_builder *b);

static inline int	ft_is_separator(char c)
{
	return (c == ' ' || c == ',' || c == '\t' || c == '\r');
}

#endif
