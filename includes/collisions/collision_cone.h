/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision_cone.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 22:18:56 by pberne            #+#    #+#             */
/*   Updated: 2026/08/28 22:20:34 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COLLISION_CONE_H
# define COLLISION_CONE_H

# include "rt.h"

float	ft_cone_collision(t_ray ray, t_cone cone);
t_v3f	ft_cone_normal(t_v3f hit_point, t_cone cone, t_v3f ray_dir);

#endif
