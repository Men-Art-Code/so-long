#include "so_long.h"

// Get the player's position
int	ft_player_position(t_game *game, char **map)
{
	int	y = 0;
	int	x;

	while (map[y] != NULL)
	{
		x = 0;
		while (map[y][x] != '\0')
		{
			if (map[y][x] == MAP_PLAYER)
			{
				/*
				Once the player's location has been stored in the struct, change
				the tile to become the floor as the player's sprite will be printed from the stored
				location rather than printing it based on the map data
				*/
				game->player_y = y;
				game->player_x = x;
				map[y][x] = MAP_FLOOR;
				return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}

/*
Does the map have a valid path to the exit
or all of the collectibles?
*/
void	ft_flood_fill(t_game *game, int y, int x)
{
	// Check for out of bounds
	// y < 0 means game->map[-1][x] is invalid
	// x < 0 means game->map[y][-1] is invalid
	// Similar concept for the other two checks, but the opposite directions
	if (y < 0 || y >= game->map_height || x < 0 || x >= game->map_width)
		return;
	// Ignore any tile that has already been visited or if it is a wall
	if (game->map_check[y][x] == MAP_WALL || game->map_check[y][x] == 'X')
		return;
	// Mark visited tiles as 'X', while checking all four directions
	game->map_check[y][x] = 'X';
	ft_flood_fill(game, y - 1, x);
	ft_flood_fill(game, y + 1, x);
	ft_flood_fill(game, y, x + 1);
	ft_flood_fill(game, y, x - 1);
}

// Check if the exit and any collectible are unvisited
t_bool	ft_check_path(t_game *game)
{
	int	y = 0;
	int	x;

	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{	/*
			If there are collectibles or the exit on the map, it means that there is no valid
			path for the flood fill algorithm
			*/
			if (game->map_check[y][x] == MAP_COLLECTIBLE || game->map_check[y][x] == MAP_EXIT)
				return (FALSE);
			x++;
		}
		y++;
	}
	return (TRUE);
}

t_bool	ft_validate_path(t_game *game, char *map_file)
{
	// Perform path validation on a duplicate map to avoid altering the original map
	game->map_check = ft_read_map(map_file);
	ft_map_dimensions(game, game->map_check);
	ft_player_position(game, game->map_check);
	ft_flood_fill(game, game->player_y, game->player_x);
	if (ft_check_path(game) == FALSE)
		return (ft_printf(PATH_ERR), FALSE);
	ft_free_map(game->map_check);
	return (TRUE);
}
