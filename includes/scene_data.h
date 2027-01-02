/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene_data.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pberne <pberne@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 15:31:29 by pberne            #+#    #+#             */
/*   Updated: 2026/08/28 22:20:32 by pberne           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCENE_DATA_H
# define SCENE_DATA_H

# include "rt.h"

/// OBJECTS STRUCTS

typedef struct s_material
{
	t_v3f				color;
	float				diffusion;
	float				reflectiveness;
	float				emission;
	float				refraction;
	int					color_tex;
	int					normal_tex;
}						t_material;

typedef struct s_ambient_light
{
	float				intensity;
	t_v3f				color;
	int					rgb_int_color;
	float				fog_density;
	int					ray_bounce;
}						t_ambient_light;

typedef struct s_rect
{
	int					x;
	int					y;
	int					w;
	int					h;
}						t_rect;

typedef struct s_camera
{
	t_v3f				position;
	t_v3f				direction;
	t_v3f				right;
	t_v3f				up;
	float				fov;
	char				noclip;
	t_rect				rect;
	int					render_mode;
	int					stereo;
	int					dirty;
	int					cache_frame;
	float				frame_count;
	float				stereo_space;
	float				stereo_offset;
	float				aperture;
	float				focus_distance;
	int					dof;
}						t_camera;

typedef struct s_skybox
{
	int					color;
	int					luminance;
}						t_skybox;

typedef struct s_light
{
	t_v3f				position;
	float				intensity;
	t_v3f				color;
}						t_light;

typedef struct s_sphere
{
	t_v3f				position;
	float				radius;
}						t_sphere;

typedef struct s_plane
{
	t_v3f				position;
	t_v3f				normal;
}						t_plane;

typedef struct s_cylinder
{
	t_v3f				position;
	t_v3f				normal;
	t_v3f				top_center;
	float				diameter;
	float				radius;
	float				height;
}						t_cylinder;

typedef struct s_cone
{
	t_v3f				position;
	t_v3f				direction;
	t_v3f				apex;
	float				diameter;
	float				radius;
	float				length;
}						t_cone;

typedef struct s_quad
{
	t_v3f				position;
	t_v3f				normal;
	t_v2f				size;
	t_v3f				u_axis;
	t_v3f				v_axis;
}						t_quad;

typedef union u_tri_points
{
	struct
	{
		t_v3f			a;
		t_v3f			b;
		t_v3f			c;
	};
	t_v3f				p[3];
}						t_tri_points;

typedef struct s_triangle
{
	t_v3f				position;
	t_v3f				points[3];
	t_v3f				normals[3];
	t_v3f				normal;
	t_v3f				uvs[3];
}						t_triangle;

typedef struct s_ellipsoid
{
	t_v3f				position;
	t_v3f				radii;
	t_v3f				inv_r2;
}						t_ellipsoid;

/// OBJECTS ENUM

typedef enum e_object_type
{
	object_type_ambient_light,
	object_type_camera,
	object_type_light,
	object_type_plane,
	object_type_sphere,
	object_type_cylinder,
	object_type_cone,
	object_type_quad,
	object_type_triangle,
	object_type_ellipsoid,
	object_type_texture_path,
	object_type_skybox,
	OBJECT_TYPE_COUNT
}						t_object_type;

/// OBJECTS UNION

typedef union u_bounds
{
	struct
	{
		t_v3f			min;
		t_v3f			max;
		t_v3f			center;
	};
	t_v3f				v[2];
}						t_bounds;

/* Contains every scene object except Lights and camera */
typedef struct s_object
{
	t_object_type		type;
	union				u_object
	{
		t_sphere		as_sphere;
		t_cylinder		as_cylinder;
		t_cone			as_cone;
		t_plane			as_plane;
		t_quad			as_quad;
		t_triangle		as_triangle;
		t_ellipsoid		as_ellipsoid;
		t_light			as_light;
	} object;
	t_material			material;
	t_bounds			bounds;
	float				pdf;
	int					bvh_leaf;
}						t_object;

typedef struct s_bounds2x
{
	t_v3f				min_x;
	t_v3f				max_x;
	t_v3f				min_y;
	t_v3f				max_y;
	t_v3f				min_z;
	t_v3f				max_z;
}						t_bounds2x;

typedef struct s_bvh_node
{
	t_bounds2x			bounds2x;
	t_bounds			bounds;
	int					split_axis;
	int					left;
	int					right;
	int					num_obj;
	int					start;
	int					parent;
}						t_bvh_node;

typedef struct s_bvh_ref
{
	t_bounds			bounds;
	int					index;
}						t_bvh_ref;

typedef struct s_bvh_task
{
	t_bvh_ref			*refs;
	t_bvh_node			*nodes;
	t_object			*objects;
	int					id;
	int					count;
	int					workers;
}						t_bvh_task;

typedef struct s_bin
{
	t_bounds			bounds;
	int					count;
}						t_bin;

typedef struct s_find_best_split_context
{
	t_bin				bins[BIN_COUNT];
	float				min_p;
	float				max_p;
	float				range;
	t_bounds			right_bounds[BIN_COUNT];
	int					right_counts[BIN_COUNT];
	t_bounds			current_bounds;
	int					current_count;
	t_bounds			left_bounds;
	int					left_counts;
}						t_find_best_split_context;

typedef struct s_bvh_best_context
{
	double				surface;
	int					axis;
	float				split_val;
}						t_bvh_best_context;

typedef struct s_texture
{
	void				*ptr;
	int					*pixels;
	t_v3f				*hdr_pixels;
	int					width;
	int					height;
}						t_texture;

typedef struct s_scene
{
	t_ambient_light		ambient_light;
	t_texture			skybox_tex;
	t_sphere			skybox_sphere;
	t_camera			*cameras;
	int					active_camera;
	int					num_cameras;
	int					num_planes;
	t_object			*planes;
	int					num_lights;
	t_light				*lights;
	int					num_objects;
	int					emissive_objects;
	int					total_emissive_count;
	t_object			*objects;
	t_bvh_node			*bvh_nodes;
	int					bvh_node_capacity;
	int					bvh_root;
	int					bvh_node_count;
	int					num_textures;
	t_texture			*textures;
	int					render_ui;
}						t_scene;

typedef struct s_data	t_data;

/// METHODS

t_scene					*ft_parse_map(t_data *d, char *filename);
t_cylinder				ft_get_processed_cylinder(t_cylinder cyl);
t_cone					ft_get_processed_cone(t_cone cone);
t_quad					ft_get_processed_quad(t_quad quad);
t_triangle				ft_get_processed_triangle(t_triangle tri);
t_ellipsoid				ft_get_processed_ellipsoid(t_ellipsoid el);
t_bounds				ft_get_minimum_bounds(t_bounds bounds);
t_bounds				ft_get_sphere_bounds(t_sphere sphere);
t_bounds				ft_get_cylinder_bounds(t_cylinder cyl);
t_bounds				ft_get_cone_bounds(t_cone cone);
t_bounds				ft_get_quad_bounds(t_quad quad);
t_bounds				ft_get_triangle_bounds(t_triangle tri);
t_bounds				ft_get_ellipsoid_bounds(t_ellipsoid el);

void					ft_setup_emissive_objects(t_scene *scene);
void					ft_update_object_pdf(t_scene *scene, int index);

// BVH
void					ft_refit_bvh(t_scene *scene, int index);

int						ft_update_bvh(t_scene *scene, int start,
							int branch_elements);
int						ft_bvh_split(t_bvh_task *task);
void					ft_fill_bins(t_find_best_split_context *c,
							t_bvh_ref *objs, int axis, int count);
void					ft_get_right_merged_bins(t_find_best_split_context *c);
void					ft_compare_merged_bins(t_find_best_split_context *c,
							t_bvh_best_context *best, int axis);
int						ft_partition_by_val(t_bvh_ref *objs, int count, int axis,
							float split_val);
t_bounds				ft_get_bounds_range(t_object *objects, int start,
							int branch_elements);

void					ft_process_objects_bounds(t_scene *scene);

#endif
