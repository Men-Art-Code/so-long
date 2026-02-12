#include "so_long.h"

// Is the map rectangle?
t_bool	ft_check_rectangle_map(t_game *game)
{
	int		length = ft_strlen(game->map[0]);
	int		y = 0; // This represents each row that the function will check

	while (game->map[y] != NULL)
	{	// If any row's length does not match with each other, it means the map is not rectangle
		if (ft_strlen(game->map[y]) != length)
			return (FALSE);
		y++;
	}
	return (TRUE);
}

// Is the map enclosed by walls?
t_bool	ft_check_walls(t_game *game)
{
	int	border = 0;

	while (border < game->map_width)
	{
		// If the top and bottom rows of the map are not walls, then return an error
		// game->map[0][border] means top row, every column
		// game->map[game->map_width - 1][border] means bottom row, every column
		if (game->map[0][border] != MAP_WALL || game->map[game->map_height - 1][border] != MAP_WALL)
			return (FALSE);
		border++;
	}
	border = 0;
	while (border < game->map_height)
	{
		// If the left and right columns of the map are not walls, then return an error
		// game->map[border][0] means left column, every row
		// game->map[border][game->map_width - 1] means right column, every row
		if (game->map[border][0] != MAP_WALL || game->map[border][game->map_width - 1] != MAP_WALL)
			return (FALSE);
		border++;
	}
	return (TRUE);
}

// Does the map only contain the required game objects?
t_bool	ft_check_map_objects(t_game *game)
{
	int	y = 0;
	int	x;

	while (game->map[y] != NULL)
	{
		x = 0;
		while (game->map[y][x] != '\0')
		{
			// Return an error if the tile does not contain any of these game objects
			if (!ft_strchr(VALID_OBJS, game->map[y][x]))
				return (FALSE);
			x++;
		}
		y++;
	}
	return (TRUE);
}

/*
Does the map contain one exit, one starting position (player)
and at least one collectible?
*/
void	ft_check_game_objects(t_game *game)
{
	int	y = 0;
	int	x;

	while (game->map[y] != NULL)
	{
		x = 0;
		while (game->map[y][x] != '\0')
		{
			if (game->map[y][x] == MAP_PLAYER)
				game->count_player++;
			if (game->map[y][x] == MAP_COLLECTIBLE)
				game->count_collectible++;
			if (game->map[y][x] == MAP_EXIT)
				game->count_exit++;
			x++;
		}
		y++;
	}
}

// Check the number of game objects
t_bool	ft_count_game_objects(t_game *game)
{
	if (game->count_player != 1 || game->count_exit != 1)
		return (FALSE);
	if (game->count_collectible < 1)
		return (FALSE);
	return (TRUE);
}

t_bool	ft_validate_map(t_game *game)
{
	if (!game->map || !game->map[0])
		return (ft_printf(EMPTY_MAP_ERR), FALSE);
	if (ft_check_rectangle_map(game) == FALSE)
		return (ft_printf(NOT_RECT_ERR), FALSE);
	ft_map_dimensions(game, game->map);
	if (ft_check_walls(game) == FALSE)
		return (ft_printf(WALL_ERR), FALSE);
	if (ft_check_map_objects(game) == FALSE)
		return (ft_printf(GAME_OBJ_ERR), FALSE);
	ft_check_game_objects(game);
	if (ft_count_game_objects(game) == FALSE)
		return (ft_printf(COUNT_OBJ_ERR), FALSE);
	return (TRUE);
}
