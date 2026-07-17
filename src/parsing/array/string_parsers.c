/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_parsers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+           +#+#+#+#+#+
	+#+ */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 15:40:00 by copilot            #+#    #+#             */
/*   Updated: 2026/07/17 15:40:00 by copilot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt.h"

static t_io_res	ft_str_grow(char **str, size_t *cap, size_t len)
{
	char	*new_str;
	size_t	new_cap;

	new_cap = 16;
	if (*cap > 0)
		new_cap = *cap * 2;
	while (new_cap <= len + 1)
		new_cap *= 2;
	new_str = ft_malloc_id(new_cap, malloc_id_parsing);
	if (*str != NULL && len > 0)
		ft_memcpy(new_str, *str, len);
	ft_free(*str);
	*str = new_str;
	*cap = new_cap;
	return (IO_RES_OK);
}

static void	ft_str_fail(char **str)
{
	ft_free(*str);
	*str = NULL;
}

static t_io_res	ft_str_append(char **buf, size_t *len, size_t *cap, uint8_t b)
{
	t_io_res	r;

	if (*len + 2 > *cap)
	{
		r = ft_str_grow(buf, cap, *len);
		if (r != IO_RES_OK)
			return (r);
	}
	(*buf)[*len] = (char)b;
	*len += 1;
	(*buf)[*len] = '\0';
	return (IO_RES_OK);
}

static t_io_res	ft_str_read(char **buf, t_rbuf *rbuf, size_t *len, size_t *cap)
{
	t_io_res	r;
	uint8_t		b;

	while (1)
	{
		r = rbuf_peek_byte(rbuf, &b);
		if (r != IO_RES_OK)
			return (r);
		if (ft_isspace(b))
			return (IO_RES_OK);
		r = rbuf_read_byte(rbuf, &b);
		if (r != IO_RES_OK)
			return (r);
		r = ft_str_append(buf, len, cap, b);
		if (r != IO_RES_OK)
			return (r);
	}
}

t_io_res	ft_parse_str(char **str, t_rbuf *rbuf)
{
	t_io_res	r;
	char		*buf;
	size_t		len;
	size_t		cap;

	if (str == NULL)
		return (IO_RES_ERR);
	*str = NULL;
	buf = NULL;
	len = 0;
	cap = 0;
	ft_str_grow(&buf, &cap, 0);
	buf[0] = '\0';
	r = ft_str_read(&buf, rbuf, &len, &cap);
	if (r == IO_RES_OK && len > 0)
		return (ft_str_fail(str), *str = buf, IO_RES_OK);
	ft_str_fail(&buf);
	if (r == IO_RES_OK)
		return (IO_RES_ERR);
	return (r);
}
