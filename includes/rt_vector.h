/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rt_vector.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 14:49:58 by pberne            #+#    #+#             */
/*   Updated: 2026/02/26 16:16:37 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RT_VECTOR_H
# define RT_VECTOR_H

# include <stddef.h>

typedef struct s_vector
{
	void	*data;
	size_t	size;
	size_t	capacity;
	size_t	elem_size;
	int		malloc_id;
}	t_vector;

void	ft_vec_init(t_vector *v, size_t elem_size, int id);
void	ft_vec_reserve(t_vector *v, size_t count);
void	*ft_vec_push(t_vector *v);
void	*ft_vec_at(t_vector *v, size_t i);
void	ft_vec_destroy(t_vector *v);

#endif
