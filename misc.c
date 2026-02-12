#include "so_long.h"

void	ft_victory(t_game *game)
{
	ft_printf("Tff zpv tppm!\n");
	ft_free(game);
}

void	ft_free(t_game *game)
{
	mlx_delete_image(game->mlx, game->sprite.wall);
	mlx_delete_image(game->mlx, game->sprite.floor);
	mlx_delete_image(game->mlx, game->sprite.exit);
	mlx_delete_image(game->mlx, game->sprite.player);
	ft_free_map(game->map);
	ft_free_collectible(game);
	mlx_close_window(game->mlx);
	mlx_terminate(game->mlx);
	exit(EXIT_SUCCESS);
}

void	ft_free_map(char **map)
{
	int	y = 0;

	while (map[y] != NULL)
	{
		free(map[y]);
		y++;
	}
	free(map);
}

// Free all collectible's sprites from each row
void	ft_free_collectible(t_game *game)
{
	int	y = 0;

	while (y < game->map_height)
	{
		free(game->sprite.collectible[y]);
		y++;
	}
	free(game->sprite.collectible);
}
