/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "rt_vector.h"

void	ft_vec_init(t_vector *v, size_t elem_size, int id)
{
	*v = (t_vector){NULL, 0, 0, elem_size, id};
}

void	ft_vec_destroy(t_vector *v)
{
	ft_free(v->data);
	ft_vec_init(v, v->elem_size, v->malloc_id);
}

void	ft_vec_reserve(t_vector *v, size_t count)
{
	size_t	cap;
	void	*data;

	if (count <= v->capacity)
		return ;
	cap = v->capacity;
	if (!cap)
		cap = 4;
	while (cap < count)
	{
		if (cap > SIZE_MAX / 2)
			ft_exit(MALLOC_FAILED);
		cap *= 2;
	}
	if (!v->elem_size || cap > SIZE_MAX / v->elem_size)
		ft_exit(MALLOC_FAILED);
	data = ft_malloc_id(cap * v->elem_size, v->malloc_id);
	if (v->size)
		ft_memcpy(data, v->data, v->size * v->elem_size);
	ft_free(v->data);
	v->data = data;
	v->capacity = cap;
}

void	*ft_vec_at(t_vector *v, size_t i)
{
	if (i >= v->size)
		return (NULL);
	return ((char *)v->data + i * v->elem_size);
}

// Growth invalidates pointers into the previous buffer.
void	*ft_vec_push(t_vector *v)
{
	void	*slot;

	if (v->size == SIZE_MAX)
		ft_exit(MALLOC_FAILED);
	ft_vec_reserve(v, v->size + 1);
	v->size++;
	slot = ft_vec_at(v, v->size - 1);
	ft_bzero(slot, v->elem_size);
	return (slot);
}
