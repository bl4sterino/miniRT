#ifndef UV_CONE_H
# define UV_CONE_H

# include "rt.h"

typedef struct s_cone_uv_context
{
	t_v2f	uv;
	t_v3f	from_base;
	t_v3f	radial;
	t_v3f	u_axis;
	t_v3f	v_axis;
	float	height;
	float	theta;
}				t_cone_uv_context;

static inline void	ft_cone_uv_axes(t_cone cone, t_cone_uv_context *c)
{
	if (fabsf(cone.direction.y) < 0.999f)
		c->u_axis = ft_v3f_normalize(ft_v3f_cross(cone.direction,
				(t_v3f){{0.0f, 1.0f, 0.0f}}));
	else
		c->u_axis = ft_v3f_normalize(ft_v3f_cross(cone.direction,
				(t_v3f){{0.0f, 0.0f, 1.0f}}));
	c->v_axis = ft_v3f_cross(cone.direction, c->u_axis);
}

static inline t_v2f	ft_cone_uv(t_v3f hit_p, t_cone cone)
{
	t_cone_uv_context	c;

	c.from_base = ft_v3f_sub(hit_p, cone.position);
	c.height = ft_v3f_dot(c.from_base, cone.direction);
	ft_cone_uv_axes(cone, &c);
	if (c.height < EPSILON)
	{
		c.uv.x = ft_v3f_dot(c.from_base, c.u_axis)
			/ (2.0f * cone.radius) + 0.5f;
		c.uv.y = ft_v3f_dot(c.from_base, c.v_axis)
			/ (2.0f * cone.radius) + 0.5f;
		return (c.uv);
	}
	c.radial = ft_v3f_sub(c.from_base,
			ft_v3f_scale(cone.direction, c.height));
	if (ft_v3f_length_squared(c.radial) < EPSILON * EPSILON)
		c.uv.x = 0.5f;
	else
	{
		c.radial = ft_v3f_normalize(c.radial);
		c.theta = atan2f(ft_v3f_dot(c.radial, c.v_axis),
				ft_v3f_dot(c.radial, c.u_axis));
		c.uv.x = 1.0f - (c.theta + PI) / (2.0f * PI);
	}
	c.uv.y = fmaxf(0.0f, fminf(c.height / cone.length, 1.0f));
	return (c.uv);
}

#endif
