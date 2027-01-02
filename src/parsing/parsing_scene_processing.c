/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_scene_processing.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 18:18:10 by pberne            #+#    #+#             */
/*   Updated: 2026/08/28 22:20:25 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rt.h"

void	ft_process_objects_bounds(t_scene *scene)
{
	int	i;

	i = 0;
	while (i < scene->num_objects)
	{
		if (scene->objects[i].type == object_type_sphere)
			scene->objects[i].bounds = ft_get_sphere_bounds(
					scene->objects[i].object.as_sphere);
		else if (scene->objects[i].type == object_type_cylinder)
			scene->objects[i].bounds = ft_get_cylinder_bounds(
					scene->objects[i].object.as_cylinder);
		else if (scene->objects[i].type == object_type_cone)
			scene->objects[i].bounds = ft_get_cone_bounds(
					scene->objects[i].object.as_cone);
		else if (scene->objects[i].type == object_type_quad)
			scene->objects[i].bounds = ft_get_quad_bounds(
					scene->objects[i].object.as_quad);
		else if (scene->objects[i].type == object_type_triangle)
			scene->objects[i].bounds = ft_get_triangle_bounds(
					scene->objects[i].object.as_triangle);
		else if (scene->objects[i].type == object_type_ellipsoid)
			scene->objects[i].bounds = ft_get_ellipsoid_bounds(
					scene->objects[i].object.as_ellipsoid);
		i++;
	}
}

void	ft_preprocess_pdfs(t_scene *scene)
{
	int		i;
	float	area;
	float	pdf;

	i = 0;
	while (i < scene->emissive_objects)
	{
		area = ft_get_object_area(scene->objects[i]);
		pdf = 1.0f / (area * (float)scene->emissive_objects);
		scene->objects[i].pdf = pdf * PI;
		i++;
	}
}

void	ft_setup_emissive_objects(t_scene *scene)
{
	int	emissive_count;
	int	i;

	emissive_count = 0;
	i = 0;
	while (i < scene->num_objects)
	{
		if (scene->objects[i].material.emission > 0.0f)
		{
			scene->objects[i].material.color = ft_v3f_scale(
					scene->objects[i].material.color,
					scene->objects[i].material.emission);
			ft_swap_objects(&scene->objects[i],
				&scene->objects[emissive_count]);
			emissive_count++;
		}
		i++;
	}
	scene->emissive_objects = emissive_count;
	ft_preprocess_pdfs(scene);
}
