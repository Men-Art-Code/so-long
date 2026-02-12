#include "so_long.h"

// Initialise the collectible's position for the tiles
int	*ft_init_collectible(t_game *game)
{
	int	y = 0;
	int	x;

	game->sprite.collectible = malloc(sizeof(mlx_image_t **) * game->map_height);
	if (!game->sprite.collectible)
		return (NULL);
	while (y < game->map_height)
	{
		game->sprite.collectible[y] = malloc(sizeof(mlx_image_t *) * game->map_width);
		if (!game->sprite.collectible[y])
			return (NULL);
		x = 0;
		while (x < game->map_width)
		{
			game->sprite.collectible[y][x] = NULL;
			x++;
		}
		y++;
	}
	return (0);
}

// mlx_texture_to_image() creates an image to store the texture that can be displayed
// mlx_image_to_window() creates a new instance to be displayed and can change position at any time
void	ft_wall_and_floor_images(t_game *game, int y, int x)
{
	game->texture.wall = mlx_load_png("textures/WALL.png");
	game->sprite.wall = mlx_texture_to_image(game->mlx, game->texture.wall);
	mlx_delete_texture(game->texture.wall);
	game->texture.floor = mlx_load_png("textures/FLOOR.png");
	game->sprite.floor = mlx_texture_to_image(game->mlx, game->texture.floor);
	mlx_delete_texture(game->texture.floor);
	if (game->map[y][x] != MAP_WALL)
		mlx_image_to_window(game->mlx, game->sprite.floor, x * TILE_SIZE, y * TILE_SIZE);
	else
		mlx_image_to_window(game->mlx, game->sprite.wall, x * TILE_SIZE, y * TILE_SIZE);
}

void	ft_collectible_image(t_game *game, int y, int x)
{
	game->texture.collectible = mlx_load_png("textures/COLLECTIBLE.png");
	game->sprite.collectible[y][x] = mlx_texture_to_image(game->mlx, game->texture.collectible);
	mlx_delete_texture(game->texture.collectible);
	if (game->map[y][x] == MAP_COLLECTIBLE)
	{
		mlx_image_to_window(game->mlx, game->sprite.floor, x * TILE_SIZE, y * TILE_SIZE);
		mlx_image_to_window(game->mlx, game->sprite.collectible[y][x], x * TILE_SIZE, y * TILE_SIZE);
		game->count_collectible++;
	}
}

void	ft_exit_image(t_game *game, int y, int x)
{
	game->texture.exit = mlx_load_png("textures/EXIT.png");
	game->sprite.exit = mlx_texture_to_image(game->mlx, game->texture.exit);
	mlx_delete_texture(game->texture.exit);
	if (game->map[y][x] == MAP_EXIT)
	{
		mlx_image_to_window(game->mlx, game->sprite.floor, x * TILE_SIZE, y * TILE_SIZE);
		mlx_image_to_window(game->mlx, game->sprite.exit, x * TILE_SIZE, y * TILE_SIZE);
	}
}

void	ft_player_image(t_game *game, int y, int x)
{
	game->texture.player = mlx_load_png("textures/PLAYER.png");
	game->sprite.player = mlx_texture_to_image(game->mlx, game->texture.player);
	mlx_delete_texture(game->texture.player);
	if (game->map[y][x] == MAP_PLAYER)
	{
		mlx_image_to_window(game->mlx, game->sprite.player, x * TILE_SIZE, y * TILE_SIZE);
	}
}

void	ft_render_map(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (game->map[y] != NULL)
	{
		x = 0;
		while (game->map[y][x] != '\0')
		{
			ft_wall_and_floor_images(game, y, x);
			ft_collectible_image(game, y, x);
			ft_exit_image(game, y, x);
			x++;
		}
		y++;
	}
}

void	ft_render_player(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			if (x == game->player_x && y == game->player_y)
				ft_player_image(game, y, x);
			x++;
		}
		y++;
	}
}
