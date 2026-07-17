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

	if (*cap == 0)
		new_cap = 16;
	else
		new_cap = *cap * 2;
	while (new_cap <= len + 1)
		new_cap *= 2;
	new_str = ft_malloc_id(new_cap, malloc_id_parsing);
	if (len > 0)
		ft_memcpy(new_str, *str, len);
	ft_free(*str);
	*str = new_str;
	*cap = new_cap;
	return (IO_RES_OK);
}

t_io_res	ft_parse_str(char **str, t_rbuf *rbuf)
{
	t_io_res r;
	char *buf;
	size_t len;
	size_t cap;
	uint8_t b;

	if (str == NULL)
		return (IO_RES_ERR);
	*str = NULL;
	buf = NULL;
	cap = 0;
	len = 0;
	r = ft_str_grow(&buf, &cap, len);
	if (r != IO_RES_OK)
		return (r);
	buf[0] = '\0';
	while (1)
	{
		r = rbuf_peek_byte(rbuf, &b);
		if (r == IO_RES_EOF)
		{
			if (len == 0)
			{
				ft_free(buf);
				return (IO_RES_EOF);
			}
			buf[len] = '\0';
			*str = buf;
			return (IO_RES_OK);
		}
		if (r != IO_RES_OK)
		{
			ft_free(buf);
			return (r);
		}
		if (ft_isspace(b))
		{
			if (len == 0)
			{
				ft_free(buf);
				return (IO_RES_ERR);
			}
			buf[len] = '\0';
			*str = buf;
			return (IO_RES_OK);
		}
		r = rbuf_read_byte(rbuf, &b);
		if (r != IO_RES_OK)
		{
			ft_free(buf);
			return (r);
		}
		if (len + 2 > cap)
		{
			r = ft_str_grow(&buf, &cap, len);
			if (r != IO_RES_OK)
			{
				ft_free(buf);
				return (r);
			}
		}
		buf[len] = (char)b;
		len += 1;
		buf[len] = '\0';
	}
}