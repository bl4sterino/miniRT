#include "rt.h"
#include <assert.h>
#include <stdio.h>

#include "bvh_quantized.h"

// Exercise flat axes, mixed signs and small features far from the origin.
// Every SIMD-decoded box must enclose the original float box.
static void	check_quantization(void)
{
	t_bvh_node	node = {0};
	t_bounds	lanes[BVH_WIDTH];
	t_bvh_vec	lo;
	t_bvh_vec	hi;
	int			i;
	int			axis;
	int			pass;

	node.mask = (1 << BVH_WIDTH) - 1;
	pass = -1;
	while (++pass < 10000)
	{
		i = -1;
		while (++i < BVH_WIDTH)
		{
			lanes[i].min = v3f(fast_rand() * 2000 - 1000,
					1e6f + fast_rand(), 42);
			lanes[i].max = ft_v3f_add(lanes[i].min,
					v3f(fast_rand() * 0.1f, 0.0625f, 0));
		}
		ft_quantize_node(&node, lanes);
		axis = -1;
		while (++axis < 3)
		{
			lo = ft_decode(node.q[axis][0], ft_bvh_step(node.step[axis]),
					node.origin[axis]);
			hi = ft_decode(node.q[axis][1], ft_bvh_step(node.step[axis]),
					node.origin[axis]);
			i = -1;
			while (++i < BVH_WIDTH)
			{
				assert(lo[i] <= lanes[i].min.v[axis]);
				assert(hi[i] >= lanes[i].max.v[axis]);
			}
		}
	}
}

static void	set_sphere(t_object *obj, t_v3f position, float radius)
{
	obj->type = object_type_sphere;
	obj->object.as_sphere = (t_sphere){position, radius};
	obj->bounds = ft_get_sphere_bounds(obj->object.as_sphere);
}

static void	check_ray(t_scene *scene, t_ray ray, float limit)
{
	float	best;
	float	dist;
	int		expected;
	int		hit;
	int		i;

	best = limit;
	expected = -1;
	i = -1;
	while (++i < scene->num_objects)
	{
		dist = ft_sphere_collision(ray, scene->objects[i].object.as_sphere);
		if (dist < best)
		{
			best = dist;
			expected = i;
		}
	}
	hit = -1;
	dist = ft_shoot_ray_against_objects(ray, limit, scene, &hit);
	assert(hit == expected);
	assert(fabsf(best - dist) < 0.0001f);
}

static void	check_scene(int count)
{
	t_scene		scene = {0};
	t_ray		ray = {0};
	int			i;

	scene.num_objects = count;
	scene.objects = calloc(count, sizeof(t_object));
	scene.bvh_nodes = calloc(ft_bvh_capacity(count), sizeof(t_bvh_node));
	i = -1;
	while (++i < count)
		set_sphere(&scene.objects[i], ft_v3f_scale(ft_v3f_random(),
				2 + 20 * fast_rand()), 0.5f);
	scene.bvh_root = ft_update_bvh(&scene, 0, count);
	assert(scene.bvh_node_count <= ft_bvh_capacity(count));
	i = -1;
	while (++i < 1000)
	{
		ray = ft_setup_ray_direction(ray, ft_v3f_random(), 1, 0);
		check_ray(&scene, ray, FT_INFINITY);
		check_ray(&scene, ray, 10.0f);
	}
	ray.origin = v3f(100, 0, 0);
	ray = ft_setup_ray_direction(ray, v3f(0, 0, 1), 1, 0);
	i = -1;
	while (++i < count)
	{
		set_sphere(&scene.objects[i], v3f(100, 0, 4), 1);
		ft_refit_bvh(&scene, i);
		check_ray(&scene, ray, FT_INFINITY);
		check_ray(&scene, ray, 3.0f);
		set_sphere(&scene.objects[i], v3f(110, 0, 4), 1);
		ft_refit_bvh(&scene, i);
		check_ray(&scene, ray, FT_INFINITY);
	}
	free(scene.bvh_nodes);
	free(scene.objects);
}

int	main(void)
{
	int	n;

	check_quantization();
	n = -1;
	while (++n <= 32)
		check_scene(n);
	check_scene(513);
	puts("BVH checks passed");
	return (0);
}
