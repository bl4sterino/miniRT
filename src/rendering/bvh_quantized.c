#include "rt.h"

_Static_assert(sizeof(t_bvh_node) == 24 + 10 * BVH_WIDTH, "BVH node padding");

// Keep the upper 16 bits of a positive float, rounding up. Reserve one
// grid interval for roundoff and use a nonzero step for planar bounds.
static uint16_t	ft_encode_step(float extent)
{
	union { uint32_t bits; float value; } scale;

	scale.value = fmaxf(extent / 254.0f, 0x1p-120f);
	return ((scale.bits + 65535u) >> 16);
}

static void	ft_quantize_axis(t_bvh_node *node, const t_bounds *lanes,
		t_bounds bounds, int axis)
{
	float	origin;
	float	step;
	float	inv;
	int		i;
	int		q;

	origin = bounds.min.v[axis];
	node->origin[axis] = origin;
	node->step[axis] = ft_encode_step(bounds.max.v[axis] - origin);
	step = ft_bvh_step(node->step[axis]);
	inv = 1.0f / step;
	i = -1;
	while (node->mask >> ++i)
	{
		// Check the actual decoded endpoints to round outwards even
		// when the subtraction or reciprocal rounded the wrong way.
		q = (int)((lanes[i].min.v[axis] - origin) * inv);
		if (origin + q * step > lanes[i].min.v[axis])
			q--;
		node->q[axis][0][i] = q;
		q = (int)((lanes[i].max.v[axis] - origin) * inv);
		if (origin + q * step < lanes[i].max.v[axis])
			q++;
		node->q[axis][1][i] = q;
	}
}

void	ft_quantize_node(t_bvh_node *node, const t_bounds *lanes)
{
	t_bounds	b;
	int			i;

	b = lanes[0];
	i = 1;
	while (node->mask >> i)
		b = ft_combine_bounds(b, lanes[i++]);
	__builtin_memset(node->q, 0, sizeof(node->q));
	i = -1;
	while (++i < 3)
		ft_quantize_axis(node, lanes, b, i);
}

static t_bounds	ft_subtree_bounds(t_bvh_node *node)
{
	t_bounds	b;
	int			axis;
	int			i;
	int			high;

	b = ft_empty_bounds();
	axis = -1;
	while (++axis < 3)
	{
		high = 0;
		i = -1;
		while (node->mask >> ++i)
			if (node->q[axis][1][i] > high)
				high = node->q[axis][1][i];
		b.min.v[axis] = node->origin[axis];
		b.max.v[axis] = b.min.v[axis] + high * ft_bvh_step(node->step[axis]);
	}
	return (b);
}

// Rebuild the local grid from the children, never from the previous grid.
// This allows a node to shrink when an object moves back.
void	ft_refit_bvh(t_scene *scene, int index)
{
	t_bounds	lanes[BVH_WIDTH];
	t_bvh_node	*node;
	int			id;
	int			i;
	int			child;

	id = scene->objects[index].bvh_leaf;
	while (id >= 0)
	{
		node = &scene->bvh_nodes[id];
		i = -1;
		while (node->mask >> ++i)
		{
			child = node->child[i];
			if (child < 0)
				lanes[i] = scene->objects[~child].bounds;
			else
				lanes[i] = ft_subtree_bounds(&scene->bvh_nodes[child]);
		}
		ft_quantize_node(node, lanes);
		id = node->parent;
	}
}
