#ifndef BVH_QUANTIZED_H
# define BVH_QUANTIZED_H

# include "rt.h"
# include <immintrin.h>

typedef __m256	t_bvh_vec;

static inline t_bvh_vec	ft_unpack(const uint8_t *q)
{
	return (_mm256_cvtepi32_ps(_mm256_cvtepu8_epi32(_mm_loadu_si64(q))));
}

// Keep world-space decoding identical to the builder's endpoint checks.
// Reassociating (origin + q * step) - ray.origin can lose small offsets.
static inline t_bvh_vec	ft_decode(const uint8_t *q, float step, float origin)
{
# ifdef __clang__
#  pragma clang fp reassociate(off)
	return (ft_unpack(q) * step + origin);
# else
	return (__builtin_assoc_barrier(ft_unpack(q) * step + origin));
# endif
}

static inline void	ft_slab(t_ray ray, const t_bvh_node *node, int k,
		t_bvh_vec *near, t_bvh_vec *far)
{
	t_bvh_vec	a;
	t_bvh_vec	b;
	float		step;

	step = ft_bvh_step(node->step[k]);
	a = ft_decode(node->q[k][0], step, node->origin[k]);
	b = ft_decode(node->q[k][1], step, node->origin[k]);
	a = (a - ray.origin.v[k]) * ray.inv_dir.v[k];
	b = (b - ray.origin.v[k]) * ray.inv_dir.v[k];
	*near = _mm256_min_ps(a, b);
	*far = _mm256_max_ps(a, b);
}

static inline int	ft_intersect_quantized(t_ray ray, const t_bvh_node *node,
		float limit, t_bvh_vec *dist)
{
	t_bvh_vec	near;
	t_bvh_vec	far;
	t_bvh_vec	a;
	t_bvh_vec	b;

	ft_slab(ray, node, 0, &near, &far);
	ft_slab(ray, node, 1, &a, &b);
	near = _mm256_max_ps(near, a);
	far = _mm256_min_ps(far, b);
	ft_slab(ray, node, 2, &a, &b);
	near = _mm256_max_ps(near, a);
	far = _mm256_min_ps(far, b);
	*dist = near;
	return (_mm256_movemask_ps((t_bvh_vec)((near <= far) & (far > 0.0f)
			& (near < limit))) & node->mask);
}
#endif
