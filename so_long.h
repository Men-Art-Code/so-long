#ifndef SO_LONG_H
# define SO_LONG_H

# include "MLX42/include/MLX42/MLX42.h"
# include "ft_printf/ft_printf.h"
# include "libft/libft.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>

# define PARAM_ERR "Error\nOnly two parameters are accepted\n"
# define FILE_EXT_ERR "Error\nMap's file extension has to be .ber\n"
# define EMPTY_MAP_ERR "Error\nMap is empty\n"
# define EMPTY_LINE_ERR "Error\nEmpty line(s) detected inside the map\n"
# define NOT_RECT_ERR "Error\nMap is not rectangle\n"
# define GAME_OBJ_ERR "Error\nGame object(s) not matched with the subject\n"
# define COUNT_OBJ_ERR "Error\nInvalid count of game object(s)\n"
# define WALL_ERR "Error\nMap is not enclosed by walls\n"
# define PATH_ERR "Error\nThere is no valid path\n"

# define MAP_FLOOR '0'
# define MAP_WALL '1'
# define MAP_COLLECTIBLE 'C'
# define MAP_EXIT 'E'
# define MAP_PLAYER 'P'

# define VALID_OBJS "PEC01"

# define BUFFER_SIZE 4096 // Limit the number of characters to be parsed for controlling map size
# define TILE_SIZE 64

typedef struct s_textures
{
	mlx_texture_t	*player;
	mlx_texture_t	*wall;
	mlx_texture_t	*floor;
	mlx_texture_t	*collectible;
	mlx_texture_t	*exit;
}					t_textures;

typedef struct s_images
{
	mlx_image_t		*player;
	mlx_image_t		*wall;
	mlx_image_t		*floor;
	mlx_image_t		***collectible;
	mlx_image_t		*exit;
}					t_images;

/*
mlx_image_t ***collectible is a three-level pointer, meaning it points to a
2D array that y and x index into. So:

collectible points to rows, each row points to columns, and each column points
to an image

mlx_image_t*** = collectible
mlx_image_t** = collectible[y]
mlx_image_t* = collectible[y][x]
Actual Image Data = *collectible[y][x]

Each * is one level of "go one step deeper". We need one more * because images
themselves are pointers, and why char **map does not need ***
*/

typedef struct s_game
{
	mlx_t			*mlx;
	t_textures		texture; // Store game object's textures for loading into images
	t_images		sprite; // Store game objects' images for display
	char			**map; // The game's map data
	char			**map_check; // The original map's duplicate for path validation using a BFS algorithm
	int				map_height;
	int				map_width;
	int				player_y; // The player's row position
	int				player_x; // The player's column position
	int				count_player;
	int				count_collectible;
	int				count_exit;
	int				count_move;
}					t_game;

// main.c
int							main(int argc, char **agrv);
void						ft_init_game(t_game *game);
void						ft_check_parameters(int argc);
int							ft_check_extension(const char *ext);

// read_map.c
int							ft_check_empty_lines(char *str);
char						**ft_read_map(char *map_file);
void						ft_map_dimensions(t_game *game, char **map);

// map_check.c
t_bool						ft_check_rectangle_map(t_game *game);
t_bool						ft_check_walls(t_game *game);
t_bool						ft_check_map_objects(t_game *game);
void						ft_check_game_objects(t_game *game);
t_bool						ft_count_game_objects(t_game *game);
t_bool						ft_validate_map(t_game *game);

// map_path_check.c
int							ft_player_position(t_game *game, char **map);
void						ft_flood_fill(t_game *game, int y, int x);
t_bool						ft_check_path(t_game *game);
t_bool						ft_validate_path(t_game *game, char *map_file);

// init_game_textures.c
int							*ft_init_collectible(t_game *game);
void						ft_wall_and_floor_images(t_game *game, int y, int x);
void						ft_collectible_image(t_game *game, int y, int x);
void						ft_exit_image(t_game *game, int y, int x);
void						ft_player_image(t_game *game, int y, int x);
void						ft_render_map(t_game *game);
void						ft_render_player(t_game *game);

// keybinds.c
void						ft_keybinds(mlx_key_data_t input, void *param);
void						ft_move_player(t_game *game, int y, int x);
int							ft_is_wall(t_game *game, int y, int x);
void						ft_obtain_collectible(t_game *game, int y, int x);
void						ft_is_exit(t_game *game, int y, int x);

// misc.c
void						ft_victory(t_game *game);
void						ft_free(t_game *game);
void						ft_free_map(char **map);
void						ft_free_collectible(t_game *game);

#endif

/*
VALGRIND: valgrind --leak-check=full ./so_long
VALGRIND: valgrind --leak-check=full ./so_long maps/error/...
VALGRIND: valgrind --leak-check=full ./so_long maps/valid/...

LEAKS: leaks -atExit -- ./so_long
LEAKS: leaks -atExit -- ./so_long maps/error/...
LEAKS: leaks -atExit -- ./so_long maps/valid/...
*/
