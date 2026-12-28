/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 15:46:58 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/27 22:58:31 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <math.h>
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h> 
# include <errno.h>
# include <stdio.h>
# include <sys/time.h>
# include <X11/keysym.h>
# include <X11/X.h>

# include "../libft/libft.h"
# include "../mlx_linux/mlx.h"

# define MAP_CHARS "01NESW \n"
# define FLOODABLE_CHARS "0NESW"
# define FLOOR_CHAR '0'
# define WALL_CHAR '1'
# define P_N_CHAR 'N'
# define P_E_CHAR 'E'
# define P_S_CHAR 'S'
# define P_W_CHAR 'W'
# define EMPTY_CHAR ' '

# define FLOOD_CHAR 'X'

# define WHITESPACE "\t\n\v\f\r "
# define N_ID "NO"
# define E_ID "EA"
# define S_ID "SO"
# define W_ID "WE"
# define F_ID "F"
# define C_ID "C"

# define WALL_SIZE 64

# define WINDOW_W 1600
# define WINDOW_H 1200

# define TURN_SPEED 1
# define MOVE_SPEED 1
# define PLAYER_R 0.15

# define ERR "Error"
# define ERR_SEPARATOR ": "
# define ERR_OPEN_FILE "failed to open .cub file: "
# define ERR_FILE "incorrect syntax for line starting with "
# define ERR_SYNTAX "incorrect syntax for "
# define ERR_SYNTAX_N "north wall texture "
# define ERR_SYNTAX_E "east wall texture "
# define ERR_SYNTAX_S "south wall texture "
# define ERR_SYNTAX_W "west wall texture "
# define ERR_SYNTAX_F "floor rgb value "
# define ERR_SYNTAX_C "ceiling rgb value "
# define ERR_SYNTAX_MAP "map is missing, incorrectly formatted or contains \
unknown symbols"
# define ERR_SYNTAX_LINE "at line "
# define ERR_RGB_MAX "color value must be between 0 and 255"
# define ERR_MAP_FORMAT "map is not fully surrounded or contains inaccessible \
areas."
# define ERR_MAP_PLAYER "player starting location missing or duplicated."
# define ERR_TEXTURE_SIZE "provided texture has incorrect dimensions."
# define ERR_FILE_TYPE "only .cub files are accepted."

typedef struct s_player
{
	char	dir;
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	int		move_x;
	int		move_y;
	int		rotate;
	int		moved;
}	t_player;

typedef struct s_ray
{
	int		pos_x;
	int		pos_y;
	double	dir_x;
	double	dir_y;
	double	offset_x;
	double	offset_y;
	double	delta_x;
	double	delta_y;
	double	hit_dist;
	int		x_step;
	int		y_step;
	double	screen_pos;
	int		side_hit;
	int		wall_height;
	int		wall_start;
	int		wall_end;
	double	wall_hit_point;
}	t_ray;

typedef struct s_img
{
	void	*img;
	int		*addr;
	int		bpp;
	int		line_size;
	int		endian;
}	t_img;

typedef struct s_rg
{
	int		*data;
	int		bpp;
	int		ls;
	int		endian;
	double	step;
	double	pos;
	int		x;
	int		y;
	
}	t_rg;

typedef struct s_game
{
	void			*mlx;
	void			*window;
	char			**map;
	char			*no_path;
	char			*so_path;
	char			*we_path;
	char			*ea_path;
	void			*no_img;
	void			*so_img;
	void			*we_img;
	void			*ea_img;
	int				f_color[3];
	int				c_color[3];
	unsigned long	f_hex;
	unsigned long	c_hex;
	int				**frame_buff;
	t_ray			ray;
	t_rg			rg;
	t_player		player;
	long long		last_ts;
	t_img			frame;
}	t_game;

//----- init func -----
void			init_empty_img(t_game *game, t_img *img, int w, int h);
void			init_mlx(t_game *game);
void			init_ray(t_ray *ray);
void			init_window(t_game *game);
void			init_game(t_game *game);
void			place_player(t_game *game, t_player *player);
unsigned long	rbg_to_hex(int *tab);

// ----- util functions -----
size_t			char_2d_nullterm_len(char **c);
char			*realloc_line(char *line, int fd);
t_game			*new_game(void);
void			dbg_print_game(t_game *game);
int				is_map_char(char c);
char			**char_2d_dup(char **array);
long long		get_microseconds(void);

// ----- error functions -----
int				print_error_generic(char *prefix);
void			print_error_custom(char *error);
int				print_syntax_error(int i, int line);

// ----- cleanup functions -----
void			free_2d_char_nullterm(char **c);
void			free_2d_ptr(void **ptr);
void			exhaust_fd(int fd);
void			del_game(t_game *game);

// ----- syntax functions -----
int				params_syntax_check(int index, char *line);
int				map_syntax_check(char *line, int fd);
int				file_syntax_valid(char *path);

// ----- data validation functions -----
int				verify_images(t_game *game);
int				data_valid(t_game *game);

// ----- parsing -----
void			parse_links(int fd, t_game *game);
void			parse_rgb(int fd, t_game *game);
int				parse_file(char *path, t_game *rtn);

int		read_file(char *path, t_game *rtn);

// ----- Raycasting/Render -----
void			new_ray(t_ray *ray);
int				raycast_screen(t_player *player, t_game *game);
void			update_frame_buffer(t_game *game, t_rg *rg, t_ray *ray, int x);
void			render_raycast(t_game *game);

// ----- movement functions -----
int 			rotate_player(t_game *game, double dir, float delta);
void			validate_move(t_game *game, double new_x, double new_y);
void			input_handler(t_game *game);

// ----- game loop functions -----
void			move_player(t_game *game, double delta);
int				engine_loop(t_game *game);

// ----- cleanup functions -----
void			clean_and_exit(t_game *game, int code);


#endif