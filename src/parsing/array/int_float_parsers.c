/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   int_float_parsers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 11:40:01 by pberne            #+#    #+#             */
/*   Updated: 2026/07/17 15:35:39 by pberne           ###   ########.fr       */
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
	if (!ft_strchr("0123456789-", b))
		return (IO_RES_ERR);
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
	int decimal;
	float frac;
	float sign = 1.0f;
	uint8_t b;
	t_io_res r;

	decimal = 0;
	frac = 0.0f;
	r = rbuf_peek_byte(rbuf, &b);
	if (!ft_strchr("0123456789-.", b))
		return (IO_RES_ERR);
	if (b == '-')
	{
		rbuf_consume(rbuf, 1);
		sign = -sign;
		r = rbuf_peek_byte(rbuf, &b);
	}

	r = rbuf_peek_byte(rbuf, &b);
	if (!ft_strchr("0123456789.", b))
		return (IO_RES_ERR);
	if (b != '.')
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
	*f = (decimal + (frac * ft_sign(decimal))) * sign;
	return (IO_RES_OK);
}