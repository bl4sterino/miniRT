#include "rt.h"

#define CONE_QUADRATIC_EPSILON 1.0e-12f

static void	ft_try_cone_root(t_ray ray, t_cone cone, float t, float *best)
{
	t_v3f	from_base;
	float	height;

	if (t <= EPSILON || t >= *best)
		return ;
	from_base = ft_v3f_sub(ft_v3f_add(ray.origin,
			ft_v3f_scale(ray.direction, t)), cone.position);
	height = ft_v3f_dot(from_base, cone.direction);
	if (height >= 0.0f && height <= cone.length)
		*best = t;
}

float	ft_cone_collision(t_ray ray, t_cone cone)
{
	t_v3f	oc;
	float	dn;
	float	on;
	float	k2;
	float	abc[3];
	float	disc;
	float	best;
	float	cap;
	float	q;

	oc = ft_v3f_sub(ray.origin, cone.position);
	dn = ft_v3f_dot(ray.direction, cone.direction);
	on = ft_v3f_dot(oc, cone.direction);
	k2 = (cone.radius / cone.length) * (cone.radius / cone.length);
	abc[0] = ft_v3f_dot(ray.direction, ray.direction) - dn * dn - k2 * dn * dn;
	abc[1] = 2.0f * (ft_v3f_dot(ray.direction, oc) - dn * on
			+ k2 * dn * (cone.length - on));
	abc[2] = ft_v3f_dot(oc, oc) - on * on
		- k2 * (cone.length - on) * (cone.length - on);
	best = FT_INFINITY;
	disc = abc[1] * abc[1] - 4.0f * abc[0] * abc[2];
	if (fabsf(abc[0]) > CONE_QUADRATIC_EPSILON && disc >= 0.0f)
	{
		q = -0.5f * (abc[1] + copysignf(sqrtf(disc), abc[1]));
		if (fabsf(q) > CONE_QUADRATIC_EPSILON)
		{
			ft_try_cone_root(ray, cone, q / abc[0], &best);
			ft_try_cone_root(ray, cone, abc[2] / q, &best);
		}
		else
			ft_try_cone_root(ray, cone, -abc[1] / (2.0f * abc[0]),
				&best);
	}
	else if (fabsf(abc[0]) <= CONE_QUADRATIC_EPSILON
		&& fabsf(abc[1]) > CONE_QUADRATIC_EPSILON)
		ft_try_cone_root(ray, cone, -abc[2] / abc[1], &best);
	cap = ft_disk_collision(ray, cone.position,
			ft_v3f_scale(cone.direction, -1.0f), cone.radius);
	if (cap < best)
		best = cap;
	return (best);
}

t_v3f	ft_cone_normal(t_v3f hit_point, t_cone cone, t_v3f ray_dir)
{
	t_v3f	from_base;
	t_v3f	normal;
	float	height;
	float	k2;

	from_base = ft_v3f_sub(hit_point, cone.position);
	height = ft_v3f_dot(from_base, cone.direction);
	if (height < EPSILON)
		normal = ft_v3f_scale(cone.direction, -1.0f);
	else
	{
		k2 = (cone.radius / cone.length) * (cone.radius / cone.length);
		normal = ft_v3f_sub(from_base,
				ft_v3f_scale(cone.direction, height));
		normal = ft_v3f_add(normal, ft_v3f_scale(cone.direction,
				k2 * (cone.length - height)));
		normal = ft_v3f_normalize(normal);
	}
	if (ft_v3f_dot(ray_dir, normal) > 0.0f)
		normal = ft_v3f_scale(normal, -1.0f);
	return (normal);
}
