/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_reader.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

#define READ_SIZE 8192

static int	refill(int fd, t_vector *buf, size_t start)
{
	ssize_t	n;

	buf->size -= start;
	if (buf->size && start)
		ft_memmove(buf->data, (char *)buf->data + start, buf->size);
	ft_vec_reserve(buf, buf->size + READ_SIZE + 1);
	n = read(fd, (char *)buf->data + buf->size, READ_SIZE);
	if (n < 0)
		ft_exit_str_fd(1, "Failed to read map\n", 2);
	buf->size += n;
	((char *)buf->data)[buf->size] = 0;
	return (n);
}

static size_t	parse_lines(t_vector *buf, size_t i, int *line, t_builder *b)
{
	char	*data;
	size_t	start;

	data = buf->data;
	start = 0;
	while (i < buf->size)
	{
		if (data[i++] != '\n')
			continue ;
		data[i - 1] = 0;
		if (!ft_parse_line(data + start, b))
			ft_parsing_error_on_line(*line);
		(*line)++;
		start = i;
	}
	return (start);
}

// Keep only the unfinished line across reads. Tokens borrow this buffer.
void	ft_read_scene(int fd, t_builder *b)
{
	t_vector	buf;
	size_t		start;
	int			line;
	int			n;

	ft_vec_init(&buf, 1, malloc_id_parsing);
	line = 1;
	n = refill(fd, &buf, 0);
	while (n)
	{
		start = parse_lines(&buf, buf.size - n, &line, b);
		n = refill(fd, &buf, start);
	}
	if (buf.size && !ft_parse_line(buf.data, b))
		ft_parsing_error_on_line(line);
	ft_vec_destroy(&buf);
}
