/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_values.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <float.h>

static int	read_sign(t_tokens *t)
{
	if (*t->cursor == '-')
	{
		t->cursor++;
		return (-1);
	}
	if (*t->cursor == '+')
		t->cursor++;
	return (1);
}

static double	read_fraction(t_tokens *t, double value)
{
	double	divisor;

	t->cursor++;
	divisor = 10.0;
	while (*t->cursor >= '0' && *t->cursor <= '9')
	{
		value += (*t->cursor++ - '0') / divisor;
		divisor *= 10.0;
	}
	return (value);
}

int	ft_read_float(t_tokens *t, float *out)
{
	double	value;
	int		sign;
	char	*start;

	if (!ft_has_token(t))
		return (0);
	sign = read_sign(t);
	start = t->cursor;
	value = 0;
	while (*t->cursor >= '0' && *t->cursor <= '9')
		value = value * 10 + (*t->cursor++ - '0');
	if (*t->cursor == '.')
		value = read_fraction(t, value);
	if (t->cursor == start || (*start == '.' && t->cursor == start + 1))
		return (0);
	if ((*t->cursor && !ft_is_separator(*t->cursor)) || value > FLT_MAX)
		return (0);
	*out = sign * value;
	return (1);
}

int	ft_read_int(t_tokens *t, int *out)
{
	long	value;
	int		sign;

	if (!ft_has_token(t))
		return (0);
	sign = read_sign(t);
	if (*t->cursor < '0' || *t->cursor > '9')
		return (0);
	value = 0;
	while (*t->cursor >= '0' && *t->cursor <= '9')
	{
		value = value * 10 + (*t->cursor++ - '0');
		if (value > (long)INT_MAX + (sign < 0))
			return (0);
	}
	if (*t->cursor && !ft_is_separator(*t->cursor))
		return (0);
	*out = value * sign;
	return (1);
}

int	ft_read_vec3(t_tokens *t, t_v3f *out)
{
	return (ft_read_float(t, &out->x) && ft_read_float(t, &out->y)
		&& ft_read_float(t, &out->z));
}
