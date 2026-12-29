/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_get_bounds_2.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/09 14:17:35 by pberne            #+#    #+#             */
/*   Updated: 2026/04/11 16:22:38 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt.h"

t_bounds	ft_get_ellipsoid_bounds(t_ellipsoid el)
{
	t_bounds	bounds;

	bounds.min = ft_v3f_sub(el.position, el.radii);
	bounds.max = ft_v3f_add(el.position, el.radii);
	return (ft_processed_bounds(bounds));
}

t_bounds	ft_get_triangle_bounds(t_triangle tri)
{
	t_bounds	bounds;
	int			i;

	bounds.min = tri.points[0];
	bounds.max = tri.points[0];
	i = 1;
	while (i < 3)
	{
		bounds.min = ft_v3f_min(bounds.min, tri.points[i]);
		bounds.max = ft_v3f_max(bounds.max, tri.points[i]);
		i++;
	}
	return (ft_processed_bounds(ft_get_minimum_bounds(bounds)));
}
