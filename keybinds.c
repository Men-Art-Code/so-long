#include "so_long.h"

void	ft_keybinds(mlx_key_data_t input, void *param)
{
	t_game		*game = param;

	if (input.action == MLX_PRESS || input.action == MLX_REPEAT)
	{
		if (input.key == MLX_KEY_W || input.key == MLX_KEY_UP)
			ft_move_player(game, -1, 0);
		if (input.key == MLX_KEY_S || input.key == MLX_KEY_DOWN)
			ft_move_player(game, 1, 0);
		if (input.key == MLX_KEY_D || input.key == MLX_KEY_RIGHT)
			ft_move_player(game, 0, 1);
		if (input.key == MLX_KEY_A || input.key == MLX_KEY_LEFT)
			ft_move_player(game, 0, -1);
		if ((input.key == MLX_KEY_ESCAPE && input.action == MLX_PRESS) || (input.key == MLX_KEY_Q && input.action == MLX_PRESS))
			ft_free(game);
	}
}

/*
In array coordinates, the origin is at the top-left. Since y represents the row
and x represents the column, the memory looks like this:

y = 0 [0][0] [0][1] [0][2] This row represents the wall
y = 1 [1][0] [1][1] [1][2]
y = 2 [2][0] [2][1] [2][2]

Going Down = y + 1
Going Up = y - 1
*/

void	ft_move_player(t_game *game, int y, int x)
{
	// tile_y and tile_x represent the target tile
	int			tile_y = game->player_y + y;
	int			tile_x = game->player_x + x;

	// If the target tile is a wall, exit the function
	if (ft_is_wall(game, tile_y, tile_x))
		return;
	ft_obtain_collectible(game, tile_y, tile_x);
	ft_is_exit(game, tile_y, tile_x);
	// If the tile is reachable, make it the player's position
	game->player_y = tile_y;
	game->player_x = tile_x;
	// Move the player's sprite to the target tile
	// Since there is only one player, it is instances[0]
	// The TILE_SIZE is how many pixels wide one tile is, which is set to 64
	game->sprite.player->instances[0].x = tile_x * TILE_SIZE;
	game->sprite.player->instances[0].y = tile_y * TILE_SIZE;
	game->count_move++;
	ft_printf("Move Count: %d\n", game->count_move);
}

// Check if the target tile is a wall
int	ft_is_wall(t_game *game, int y, int x)
{
	// Check for out of bounds
	if (y < 0 || x < 0 || y >= game->map_height || x >= game->map_width)
		return (0);
	return (game->map[y][x] == MAP_WALL);
}

// Check if the target tile is a collectible
void	ft_obtain_collectible(t_game *game, int y, int x)
{
	if (game->map[y][x] == MAP_COLLECTIBLE)
	{
		// Set the tile to floor so the game does not count the collectible when stepped on
		game->map[y][x] = MAP_FLOOR;
		if (game->sprite.collectible[y][x])
		{
			// Set to NULL again to avoid garbage values
			mlx_delete_image(game->mlx, game->sprite.collectible[y][x]);
			game->sprite.collectible[y][x] = NULL;
		}
		game->count_collectible--;
	}
}

// Check if the target tile is the exit
void	ft_is_exit(t_game *game, int y, int x)
{
	if (game->map[y][x] == MAP_EXIT)
	{
		if (game->count_collectible == 0)
			ft_victory(game);
	}
}
