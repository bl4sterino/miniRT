#include "rt.h"

static void	ft_add_cone_float(t_list **lst, int id, size_t offset)
{
	t_parsing_data	d;

	d = (t_parsing_data){p_float, offset, 0};
	ft_lstadd_back(lst, ft_lstnew_gc_id(ft_get_pdata(id, d), id));
}

t_struct_parser_data	*ft_get_parser_cone(int id)
{
	t_struct_parser_data	*parser;
	t_list					*lst;

	parser = ft_malloc_id(sizeof(t_struct_parser_data), id);
	parser->type = object_type_cone;
	lst = 0;
	ft_add_cone_float(&lst, id, offsetof(t_cone, position.x));
	ft_add_cone_float(&lst, id, offsetof(t_cone, position.y));
	ft_add_cone_float(&lst, id, offsetof(t_cone, position.z));
	ft_add_cone_float(&lst, id, offsetof(t_cone, direction.x));
	ft_add_cone_float(&lst, id, offsetof(t_cone, direction.y));
	ft_add_cone_float(&lst, id, offsetof(t_cone, direction.z));
	ft_add_cone_float(&lst, id, offsetof(t_cone, diameter));
	ft_add_cone_float(&lst, id, offsetof(t_cone, length));
	parser->element_lst = lst;
	parser->material_lst = ft_get_parser_material(id);
	return (parser);
}

t_cone	ft_get_processed_cone(t_cone cone)
{
	cone.radius = cone.diameter * 0.5f;
	cone.apex = ft_v3f_add(cone.position,
			ft_v3f_scale(cone.direction, cone.length));
	return (cone);
}
