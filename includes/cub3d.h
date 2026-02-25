/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 11:08:32 by cbotel            #+#    #+#             */
/*   Updated: 2025/11/06 12:30:49 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# ifndef DEBUG
#  define DEBUG 0
# endif

# include <mlx.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include <fcntl.h>
# include <math.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

/* Build-flavor helper so code can check a single macro */
# ifdef BONUS
#  define BONUS_ENABLED 1
# else
#  define BONUS_ENABLED 0
# endif

# define WIDTH 1280
# define HEIGHT 720
# define BLOCK 64

# define NORTH 0
# define SOUTH 1
# define EAST 2
# define WEST 3

# define PI 3.14159265359
/* FOV: PI / 3 */
# define FOV 1.047197551
# define PLAYER_RADIUS 0.1f
/* add tiny margin to avoid rounding errors; we check "ahead".
   if it feels too sticky, increase slightly */
# define COLLISION_MARGIN 0.05f
# define MOVE_SPEED 0.05f
# define ROT_SPEED 0.03f
/* darkening intensity factor for distance shading */
# define SHADE 0.2f
/* darken horizontal hits (0.8 ~ 20%) */
# define SIDE_SHADE 0.8f
/*  ambient floor, how dark it get's */
# define MIN_SHADE 0.20f

/* Mouse control configuration (from Lukas version) */
# define MOUSE_SENSITIVITY 0.0025f
# define MOUSE_EDGE_MARGIN 50

/* Minimap configuration (from Lukas version) */
# define DEFAULT_MINIMAP_WALL_COLOR 0x8B4513
# define DEFAULT_MINIMAP_FLOOR_COLOR 0x777777
# define MINIMAP_CELL_SIZE 8
# define MINIMAP_DEFAULT_WIDTH 160
# define MINIMAP_DEFAULT_HEIGHT 160
/* MINIMAP_CELL_SIZE * 3 */
# define MINIMAP_MIN_DIMENSION 24
/* Minimap FOV ray highlight color */
# define MINIMAP_FOV_COLOR 0xFFAA55
# define MINIMAP_BORDER_COLOR 0x000000
# define MINIMAP_BORDER_SIZE 2
# define MINIMAP_RAY_LEN 5.0f
# define MINIMAP_FOV_COLOR 0xFFAA55
# define MINIMAP_RAY_COUNT 48
# define FB_VERT_WALL 0xFFFFFF
# define FB_HOR_WALL 0xAAAAAA
# define FB_DOOR 0x663300
/* door opening speed */
# define DOOR_SPEED 0.9f
/* distance to door to open */
# define DOOR_REACH 2.0f
/* Auto-close after n seconds */
# define DOOR_CLOSE_TIME 2.0f

typedef enum e_cell
{
	EMPTY = '0',
	WALL = '1',
	DOOR = '2'
}	t_cell;

typedef struct s_vec
{
	float	x;
	float	y;
}	t_vec;

/* Simple point types (from Lukas version) */
typedef struct s_ipoint
{
	int		x;
	int		y;
}	t_ipoint;

typedef struct s_fpoint
{
	float	x;
	float	y;
}	t_fpoint;

typedef struct s_tex
{
	void	*img;
	int		*data;
	int		width;
	int		height;
	int		bpp;
	int		line_len;
	int		endian;
}	t_tex;

/* *tex:	pointer to chosen wall texture       */
/* tex_x:	texture column (0..width-1)          */
/* tex_pos:	current vertical position in texture */
/* step:	how much to move per screen pixel    */
typedef struct s_slice
{
	int		start;
	int		end;
	int		fallb_color;
	int		ceil_color;
	int		floor_color;
	t_tex	*tex;
	int		tex_x;
	float	tex_pos;
	float	step;
}	t_slice;

/* open: 1.0 is fully open */
typedef struct s_door
{
	t_vec	pos;
	float	open;
	bool	opening;
	bool	locked;
	float	auto_close_timer;
}	t_door;

typedef struct s_texinfo
{
	int		width;
	int		height;
	int		bpp;
	int		line_length;
	int		endian;
	char	*addr;
}			t_texinfo;

typedef struct s_color_acc
{
	long	sum_r;
	long	sum_g;
	long	sum_b;
	int		samples;
}			t_color_acc;

/* angle:		viewing direction (radians, 0 = east)          */
/* ray_angle:	current ray’s absolute angle                   */
/* dir:			player's forward facing unit vector:           */
/*				dir.x = cos(angle),                            */
/*				dir.y = -sin(angle)                            */
/* plane:		camera plane (perp to dir),                    */
/*				scaled by tan(FOV/2)                           */
/* grid:		current grid cell ((int)pos.x, (int)pos.y)     */
/* ray_dir:		ray direction vector (cos(angle), -sin(angle)) */
/* delta_dist:	step size to cross 1 grid cell in X/Y          */
/* grid_dist:	initial distance to first grid boundary        */
/* step:		step direction (-1 or +1) in X/Y               */
/* side:		0 = vertical, 1 = horizontal wall hit          */
/* wall_dir:	0=N, 1=S, 2=E, 3=W (for texture selection)     */
/* perp_dist:	perpendicular distance (fisheye corrected)     */
typedef struct s_player
{
	t_vec	pos;
	float	angle;
	float	ray_angle;
	t_vec	dir;
	t_vec	plane;

	t_vec	grid;
	t_vec	ray_dir;
	t_vec	delta_dist;
	t_vec	grid_dist;
	t_vec	step;

	int		side;
	bool	door;
	int		wall_dir;
	float	perp_dist;

	bool	key_up;
	bool	key_down;
	bool	key_left;
	bool	key_right;
	bool	left_rotate;
	bool	right_rotate;
	bool	key_space;
	bool	allow_slide;
}	t_player;

/* Mouse state (from Lukas version) */
typedef struct s_mouse
{
	int		last_x;
	int		last_y;
	bool	initialized;
	bool	warp_in_progress;
	bool	ignore_next;
	bool	needs_recenter;
	float	accum_delta;
}	t_mouse;

typedef struct s_map
{
	char			**grid;
	int				width;
	int				height;
	int				minimap_wall_color;

	char			*no_texture;
	char			*so_texture;
	char			*we_texture;
	char			*ea_texture;
	char			*door_texture;

	t_tex			no_tex;
	t_tex			so_tex;
	t_tex			we_tex;
	t_tex			ea_tex;
	t_tex			door_tex;

	int				floor_color;
	int				ceiling_color;

	struct s_game	*game_ref;
}	t_map;

typedef struct s_img
{
	void	*ptr;
	char	*data;
	int		bpp;
	int		size_line;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		img;

	t_player	player;
	t_map		*map;

	t_door		*doors;
	int			door_count;

	int			mm_show;
	int			mm_x;
	int			mm_y;
	int			mm_w;
	int			mm_h;
	int			mm_frame;
	int			mm_interval;
	double		frame_time;
	double		last_time;
	int			target_fps;
	float		delta_t;

	t_mouse		mouse;
}	t_game;

/* Minimap (from Lukas version) */
typedef struct s_minimap_ctx
{
	int		cell;
	int		rows;
	int		cols;
	float	start_x;
	float	start_y;
	int		base_x;
	int		base_y;
	float	offset_x;
	float	offset_y;
}	t_minimap_ctx;

typedef struct s_minimap_state
{
	int		screen_x;
	int		screen_y;
	int		map_x;
	int		map_y;
	int		color;
}	t_minimap_state;

t_map		*get_map(void);
int			init_game(t_game *game);
int			draw_loop(t_game *game);

void		render_column(t_game *game, float angle, int screen_x);

float		calc_ray_dist(t_player *p);
void		run_dda(t_game *game, t_player *player, t_map *map);

t_door		*find_door_at(t_game *game, t_vec grid);
bool		dda_handle_door(t_game *game);
t_door		*find_door_in_front(t_game *g);
void		try_toggle_door(t_game *g);
void		update_doors(t_game *game, float dt);

void		recenter_mouse(t_game *game);
int			mouse_destroy(t_game *game);
void		destroy_images(t_game *game);
void		free_map(t_map *map); // TODO temp version
int			exit_game(t_game *game);

t_img		init_img(void *mlx);
void		put_pixel(t_img *img, int x, int y, int color);
void		clear_image(t_img *img);

void		init_dda(t_player *p, float angle);
void		init_dda_from_plane(t_player *p, int screen_x);
void		update_camera(t_player *player);

void		init_doors(t_game *game);
void		try_open_door(t_game *game, t_player *player);

int			key_press(int keysym, t_game *game);
int			key_release(int keysym, t_game *game);
void		init_player(t_player *player);
void		check_door_interaction(t_game *game);

void		update_player_rotation(t_game *game);
void		move_player(t_game *game);

/* movement/collision helpers */
int			is_blocked_cell(float x, float y, t_map *map);

t_slice		make_slice(t_game *game);

int			init_textures(t_game *g);

t_vec		vec_new(float x, float y);
t_vec		vec_add(t_vec a, t_vec b);
t_vec		vec_scale(t_vec v, float sc);
void		ft_bzero(void *s, size_t n);
float		get_delta_time(void);

/* Parsing (from Lukas version) */
int			parse_file(char *filename, t_game *game);
int			parse_textures(char *line, t_game *game);
int			parse_colors(char *line, t_game *game);
int			load_map_grid(t_game *game, char *filename);
int			validate_map(t_game *game);
int			starts_with_token(const char *line, const char *tok);
int			is_valid_map_char(char c);
int			is_player_char(char c);
int			find_player(t_game *game);
int			check_walls(t_game *game);
int			is_map_start(char *line);
int			count_map_lines_process(char *line, int *started, int *seen_empty);
void		fill_grid_body(t_game *game, int fd);

void		minimap_init(t_game *game);
void		minimap_update_dimensions(t_game *game);
void		minimap_draw(t_game *game);
void		minimap_prepare(t_game *game, t_minimap_ctx *ctx);
void		minimap_draw_tiles(t_game *game, t_minimap_ctx *ctx);
void		minimap_fill_background(t_game *game);
void		minimap_draw_border(t_game *game);
int			minimap_in_bounds(t_game *game, int x, int y);
int			minimap_world_to_pixel(t_game *game, t_minimap_ctx *ctx,
				t_fpoint world, t_ipoint *out);
int			minimap_floor_color_value(t_game *game);
void		minimap_draw_fov(t_game *game, t_minimap_ctx *ctx,
				t_ipoint origin);
void		update_minimap_wall_color(t_game *game);
void		minimap_blit_point(t_game *game, t_ipoint pos);

/* Mouse controls (from Lukas version) */
int			mouse_move(int x, int y, t_game *game);
void		player_wrap_angle(t_player *player);

/* Utils (from Lukas version) */
void		error_exit(char *message);
void		parse_error_exit(t_game *game, char *message);
int			rgb_to_int(int r, int g, int b);
char		*get_next_line(int fd);
void		gnl_cleanup(void);
int			ft_strncmp(const char *s1, const char *s2, size_t n);
size_t		ft_strlen(const char *s);
char		*ft_strdup(const char *s);
int			is_space(char c);
void		trim_line_end(char *line);
char		*dup_trimmed_segment(char *start);
void		fill_column(t_game *game, int x, t_slice slice);

#endif
