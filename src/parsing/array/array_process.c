/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 18:44:58 by pberne            #+#    #+#             */
/*   Updated: 2026/07/16 22:12:08 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt.h"

t_io_res	ft_parse_int(int *d, t_rbuf *rbuf)
{
	int			i;
	t_io_res	r;
	uint8_t		b;
	int			sign;

	sign = 1;
	i = 0;
	r = rbuf_peek_byte(rbuf, &b);
	if (r != IO_RES_OK)
		return (r);
	if (b == '-')
	{
		rbuf_consume(rbuf, 1);
		sign = -sign;
	}
	while (1)
	{
		r = rbuf_peek_byte(rbuf, &b);
		if (r != IO_RES_OK)
			return (r);
		if (b < '0' || b > '9')
			break ;
		i = i * 10 + b - '0';
		rbuf_consume(rbuf, 1);
	}
	*d = i * sign;
	return (IO_RES_OK);
}

t_io_res	ft_parse_float_frac(float *d, t_rbuf *rbuf)
{
	float		f;
	t_io_res	r;
	uint8_t		b;
	int			frac_count;

	frac_count = 0;
	f = 0.0f;
	while (1)
	{
		r = rbuf_peek_byte(rbuf, &b);
		if (r != IO_RES_OK)
			return (r);
		if (b < '0' || b > '9')
			break ;
		f = f * 10 + b - '0';
		frac_count++;
		rbuf_consume(rbuf, 1);
	}
	while (frac_count)
	{
		f /= 10.0f;
		frac_count--;
	}
	*d = f;
	return (IO_RES_OK);
}

t_io_res	ft_parse_float(float *f, t_rbuf *rbuf)
{
	int			decimal;
	float		frac;
	uint8_t		b;
	t_io_res	r;

	decimal = 0;
	frac = 0.0f;
	ft_parse_int(&decimal, rbuf);
	r = rbuf_peek_byte(rbuf, &b);
	if (r != IO_RES_OK)
		return (r);
	if (b == '.')
	{
		rbuf_consume(rbuf, 1);
		r = ft_parse_float_frac(&frac, rbuf);
		if (r != IO_RES_OK)
			return (r);
	}
	*f = decimal + (frac * ft_sign(decimal));
	return (IO_RES_OK);
}

t_io_res	ft_consume_line(t_rbuf *rbuf)
{
	uint8_t		c;
	t_io_res	r;

	while (1)
	{
		r = rbuf_read_byte(rbuf, &c);
		if (r != IO_RES_OK)
			return (r);
		if (c == '\n')
			return (IO_RES_OK);
	}
}

t_io_res	ft_parse_a(t_rbuf *rbuf, t_parsed_object *o)
{
	(void)rbuf;
	o->type = object_type_ambient_light;
	return (IO_RES_OK);
}

t_io_res	ft_parse_c(t_rbuf *rbuf, t_parsed_object *o)
{
	float	test;

	test = 0;
	ft_parse_float(&test, rbuf);
	o->type = object_type_camera;
	ft_printf("%f", test);
	return (IO_RES_OK);
}

t_io_res	ft_parse_object(uint8_t *t, t_rbuf *rbuf, t_parsed_object *o)
{
	if (t[0] == 'A' && ft_isspace(t[1]))
		return (ft_parse_a(rbuf, o));
	else if (t[0] == 'C' && ft_isspace(t[1]))
		return (ft_parse_c(rbuf, o));
	else if (t[0] == 'L' && ft_isspace(t[1]))
		o->type = object_type_camera;
	else if (t[0] == 'p' && t[1] == 'l' && ft_isspace(t[2]))
		o->type = object_type_plane;
	else if (t[0] == 's' && t[1] == 'p' && ft_isspace(t[2]))
		o->type = object_type_sphere;
	else if (t[0] == 'c' && t[1] == 'y' && ft_isspace(t[2]))
		o->type = object_type_cylinder;
	else if (t[0] == 'q' && ft_isspace(t[1]))
		o->type = object_type_quad;
	else if (t[0] == 't' && ft_isspace(t[1]))
		o->type = object_type_triangle;
	else if (t[0] == 'e' && t[1] == 'l' && ft_isspace(t[2]))
		o->type = object_type_ellipsoid;
	else if (t[0] == 't' && t[1] == 'e' && t[2] == 'x' && ft_isspace(t[3]))
		o->type = object_type_texture_path;
	else if (t[0] == 's' && t[1] == 'k' && t[2] == 'y' && ft_isspace(t[3]))
		o->type = object_type_skybox;
	else if (t[0] == 'o' && t[1] == 'b' && t[2] == 'j' && ft_isspace(t[3]))
		o->type = object_type_wavefront;
	else
		return (IO_RES_ERR);
	return (IO_RES_OK);
}

t_io_res	ft_parse_line_rbuf(t_rbuf *rbuf, t_parsed_object *o)
{
	t_io_res	r;
	uint8_t		t[4];
	size_t		i;

	i = 1;
	while (1)
	{
		r = rbuf_read_byte(rbuf, &t[0]);
		if (r != IO_RES_OK)
			return (r);
		if (!ft_isspace(t[0]) && t[0] != '\n')
			break ;
	}
	while (i < 4)
	{
		r = rbuf_read_byte(rbuf, &t[i]);
		if (r != IO_RES_OK || t[i] == 0 || t[i] == '\n')
			return (r);
		if (t[i] == ' ' || t[i] == '\t')
			break ;
		i++;
	}
	o->type = -1;
	ft_parse_object(t, rbuf, o);
	return (IO_RES_OK);
}

t_io_res	ft_rt_iter_next(t_rt_parser_iter *self, t_parsed_object *o)
{
	t_io_res	r;

	r = ft_parse_line_rbuf(&self->rbuf, o);
	if (r != IO_RES_OK)
		return (r);
	r = ft_consume_line(&self->rbuf);
	return (r);
}
