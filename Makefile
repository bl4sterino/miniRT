# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pberne <pberne@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/30 11:15:39 by pberne            #+#    #+#              #
#    Updated: 2026/07/17 16:31:30 by pberne           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

LIBOBJ_PREFIX = libobj
LIBMEM_PREFIX = libobj/libmem
LIBIO_PREFIX = libobj/libio

CC = cc
CFLAGS = -g3 -Ofast -Wall -Wextra -Werror
 #DFLAGS = -Ofast -Wall -Wextra -Werror 
DFLAGS = -g3 -Wall -Wextra -Werror 
RTFLAGS = -lXext -lX11 -lm -L$(LIBOBJ_PREFIX) -lobj -L$(LIBIO_PREFIX) -lio -L$(LIBMEM_PREFIX) -lmem

LIBFT_DIR = _libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_DEBUG = $(LIBFT_DIR)/libft_DEBUG.a
MLX_DIR = .minilibx-linux
MLX = $(MLX_DIR)/libmlx_Linux.a
NAME = miniRT
D_NAME = miniRT_debug
BENCH_NAME = bench_minirt
SRC_DIR = src/
OBJ_DIR = obj/
INCLUDES_DIR =	-Iincludes \
				-Iincludes/collisions \
				-Iincludes/uvs \
				-I$(LIBFT_DIR)/includes \
				-I$(LIBFT_DIR)/includes/vectors \
				-I$(LIBFT_DIR)/includes/inlines \
				-I$(MLX_DIR) \
				-I$(LIBOBJ_PREFIX) \
				-I$(LIBIO_PREFIX) \
				-I$(LIBMEM_PREFIX)

MAIN = main

FILES = main_utils \
		update \
		time \
		image \
		image2 \
		exit \
		exit_2 \
		scene \
		debug/debug_gc \
		input/camera \
		input/camera_count \
		input/focus_and_cursor \
		input/input \
		input/input_get \
		input/key_controls \
		input/key_hook \
		input/object_controls \
		input/object_extra \
		input/object_input \
		input/object_movement \
		input/object_rotation \
		input/object_selection \
		input/render_settings \
		input/render_dof_settings \
		monitoring/clock \
		monitoring/clock_2 \
		parsing/array/array_parser \
		parsing/array/array_process \
		parsing/array/int_float_parsers \
		parsing/array/string_parsers \
		parsing/array/skip_parsers \
		parsing/parsing_data_dict \
		parsing/parsing_scene \
		parsing/parsing_scene_allocator \
		parsing/parsing_scene_extractor \
		parsing/parsing_scene_processing \
		parsing/parsing_material \
		parsing/parsing_A_C_L \
		parsing/parsing_sp \
		parsing/parsing_pl_cy \
		parsing/parsing_q \
		parsing/parsing_t \
		parsing/parsing_texture \
		parsing/create_hdr_tex \
		parsing/parsing_ellipsoid \
		parsing/parsing_skybox \
		parsing/parsing_scene_push_A_C_L_shapes \
		parsing/parsing_scene_push_planes_tex_sky \
		parsing/parsing_normalization \
		parsing/parsing_error \
		parsing/parsing_get_bounds \
		parsing/parsing_get_bounds_2 \
		parsing/obj \
		ui/ui_elements \
		ui/hud_display \
		ui/ui_draw_floating \
		rendering/thread_routine \
		rendering/thread_routine_target_caching \
		rendering/thread_routine_target_caching_dof \
		rendering/render \
		rendering/render_mode \
		rendering/viewport \
		rendering/bvh_builder \
		rendering/bvh_builder_split_utils \
		rendering/bvh_builder_utils \
		rendering/bvh_ray_debug \
		rendering/bvh_ray \
		rendering/bvh_ray_light \
		rendering/ray_to_color \
		rendering/ray_to_color_utils \
		rendering/shoot_ray_smart \
		rendering/object_utils/triangle_utils \
		rendering/post_processing/post_process \
		rendering/camera/grid \
		rendering/camera/frame_cleaner \
		utils/camera_vectors_utils \
		utils/data_utils \
		utils/rect

ALL_FILES = $(MAIN) $(FILES)

SRCS = $(addprefix $(SRC_DIR),  $(addsuffix .c, $(ALL_FILES)))

OBJ = $(addprefix $(OBJ_DIR), $(addsuffix .o, $(ALL_FILES)))
DEP = $(addprefix $(OBJ_DIR), $(addsuffix .d, $(ALL_FILES)))

D_OBJ = $(addprefix $(OBJ_DIR), $(addsuffix _DEBUG.o, $(ALL_FILES)))
D_DEP = $(addprefix $(OBJ_DIR), $(addsuffix _DEBUG.d, $(ALL_FILES)))

DEPFLAGS = -MMD

.PHONY: clean fclean all libft re debug libft-rebuild libft-debug-rebuild bench

all: $(NAME)

-include $(LIBIO_PREFIX)/module.mk

-include $(LIBMEM_PREFIX)/module.mk

-include $(LIBOBJ_PREFIX)/module.mk

debug: $(D_NAME)

ifneq (,$(filter bench,$(MAKECMDGOALS)))
    MAIN = benchmark/main_bvh
    NAME = $(BENCH_NAME)
else
    MAIN = main
endif

bench: $(NAME)

ALL_FILES = $(MAIN) $(FILES)

$(NAME): $(LIBFT) $(MLX) $(OBJ) $(LIBOBJ_DEST) $(LIBIO_DEST) $(LIBMEM_DEST)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX) -o $(NAME) $(RTFLAGS)

$(D_NAME): $(LIBFT_DEBUG) $(MLX) $(D_OBJ) $(LIBOBJ_DEST) $(LIBIO_DEST) $(LIBMEM_DEST)
	$(CC) $(DFLAGS) $(D_OBJ) $(LIBFT_DEBUG) $(MLX) -o $(D_NAME) $(RTFLAGS)
	

$(MLX):
	$(MAKE) -C $(MLX_DIR)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c | obj
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES_DIR) -c $< -o $@

$(OBJ_DIR)%_DEBUG.o: $(SRC_DIR)%.c | obj
	mkdir -p $(dir $@)
	$(CC) $(DFLAGS) $(DEPFLAGS) $(INCLUDES_DIR) -c $< -o $@


$(LIBFT): libft-rebuild
	@true

libft-rebuild:
	$(MAKE) -C $(LIBFT_DIR) all

$(LIBFT_DEBUG): libft-debug-rebuild
	@true

libft-debug-rebuild:
	$(MAKE) -C $(LIBFT_DIR) debug


obj:
	mkdir -p $@

clean: libobj_clean libio_clean libmem_clean
	rm -f $(OBJ) $(D_OBJ) $(DEP) $(D_DEP)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME) $(D_NAME) $(BENCH_NAME) $(LIBOBJ_DEST) $(LIBIO_DEST) $(LIBMEM_DEST)
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(MLX_DIR) clean

re:
	$(MAKE) fclean
	$(MAKE) all

-include $(DEP) $(D_DEP)
