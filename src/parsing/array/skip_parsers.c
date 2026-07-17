/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   skip_parsers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 11:45:00 by pberne            #+#    #+#             */
/*   Updated: 2026/07/17 15:01:02 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt.h"

t_io_res	ft_consume_line(t_rbuf *rbuf)
{
	uint8_t		b;
	t_io_res	r;

	while (1)
	{
		r = rbuf_read_byte(rbuf, &b);
		if (r != IO_RES_OK)
			return (r);
		if (b == '\n')
			return (IO_RES_OK);
	}
}

// Consumes whitespaces until a character is met,
// returns an error if there was no space
t_io_res	ft_skip_space(t_rbuf *rbuf)
{
	uint8_t b;
	t_io_res r;
	r = rbuf_peek_byte(rbuf, &b);
	if (r != IO_RES_OK)
		return (r);
	if (!ft_isspace(b))
		return (IO_RES_ERR);
	rbuf_consume(rbuf, 1);
	while (1)
	{
		r = rbuf_peek_byte(rbuf, &b);
		if (r != IO_RES_OK)
			return (r);
		if (!ft_isspace(b))
			break ;
		rbuf_consume(rbuf, 1);
	}
	return (IO_RES_OK);
}