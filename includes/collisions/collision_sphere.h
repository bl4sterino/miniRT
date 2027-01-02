/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision_sphere.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 13:30:12 by pberne            #+#    #+#             */
/*   Updated: 2026/03/30 11:13:23 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COLLISION_SPHERE_H
# define COLLISION_SPHERE_H

# include "rt.h"

// Measure the closest approach directly. Subtracting squared ray distances
// loses the radius of small, distant spheres and gives order-dependent hits.
static inline float	ft_sphere_collision(t_ray ray, t_sphere sphere)
{
	t_v3f	offset;
	float	dir_sq;
	float	closest;
	float	half_chord_sq;
	float	t;

	offset = ft_v3f_sub(sphere.position, ray.origin);
	dir_sq = ft_v3f_dot(ray.direction, ray.direction);
	closest = ft_v3f_dot(offset, ray.direction) / dir_sq;
	offset.v -= ray.direction.v * closest;
	half_chord_sq = sphere.radius * sphere.radius - ft_v3f_dot(offset, offset);
	if (half_chord_sq < 0.0f)
		return (FT_INFINITY);
	t = closest - sqrtf(half_chord_sq / dir_sq);
	if (t < EPSILON)
		t = closest + sqrtf(half_chord_sq / dir_sq);
	if (t < EPSILON)
		return (FT_INFINITY);
	return (t);
}

#endif
