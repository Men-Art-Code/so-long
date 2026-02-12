#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	game;

	/*
	ft_bzero() sets every byte in game to 0, such as:
	Pointers = NULL
	Integers = 0
	Booleans = false
	Structs Inside Structs = 0
	This ensures the struct starts in a clean, predictable state (making free() and game->mlx check safe)
	*/
	ft_bzero(&game, sizeof(t_game));
	ft_check_parameters(argc);
	ft_check_extension(argv[1]);
	game.map = ft_read_map(argv[1]);
	if (!game.map)
		return (1);
	if (ft_validate_map(&game) == FALSE)
		return (ft_free_map(game.map), 1);
	if (ft_validate_path(&game, argv[1]) == FALSE)
		return (ft_free_map(game.map), ft_free_map(game.map_check), 1);
	ft_init_game(&game);
	ft_free(&game);
	return (0);
}

void	ft_init_game(t_game *game)
{
	game->count_player = 0;
	game->count_collectible = 0;
	game->count_exit = 0;
	game->count_move = 0;
	game->mlx = mlx_init(TILE_SIZE * game->map_width, TILE_SIZE * game->map_height, "Ejmc Nf", false);
	if (!(game->mlx))
		ft_free_map(game->map);
	ft_init_collectible(game);
	ft_render_map(game);
	ft_render_player(game);
	mlx_key_hook(game->mlx, &ft_keybinds, game);
	mlx_loop(game->mlx);
}

void	ft_check_parameters(int argc)
{
	if (argc != 2)
	{
		ft_printf(PARAM_ERR);
		exit(EXIT_FAILURE);
	}
}

// Is the map's file extension valid?
int	ft_check_extension(const char *ext)
{
	int	length = ft_strlen(ext);

	// If the argument's length is less than 4, it means ".ber" does not exist
	// Keep checking from the last character and decrement it until all of the requirements have been met
	if (length < 4 || ext[length - 1] != 'r' || ext[length - 2] != 'e'
		|| ext[length - 3] != 'b' || ext[length - 4] != '.')
	{
		ft_printf(FILE_EXT_ERR);
		exit(EXIT_FAILURE);
	}
	return (0);
}
