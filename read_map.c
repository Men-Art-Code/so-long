#include "so_long.h"

int	ft_check_empty_lines(char *str)
{
	int	index = 0;

	// Check for an empty line at the start
	if (!str || str[0] == '\n')
		return (1);
	while (str[index + 1] != '\0')
	{
		// This checks if the next line is a blank
		if (str[index] == '\n' && str[index + 1] == '\n') // The first '\n' signifies the end of the first line, and the next signifies an empty line
			return (1);
		index++;
	}
	// Check for an empty line at the end
	if (str[index] == '\n')
		return (1);
	return (0);
}

char	**ft_read_map(char *map_file)
{
	int		fd;
	int		bytes_read = 0;
	char	*buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	char	**map;

	if (!buffer)
		return (NULL);
	fd = open(map_file, O_RDONLY);
	if (fd < 0)
		return (free(buffer), NULL);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read < 0)
		return (free(buffer), close(fd), NULL);
	if (ft_check_empty_lines(buffer))
		return (ft_printf(EMPTY_LINE_ERR), free(buffer), close(fd), NULL);
	buffer[bytes_read] = '\0';
	// Get rid of the '\n' character to ensure the map's size is correct
	map = ft_split(buffer, '\n');
	free(buffer);
	close(fd);
	return (map);
}

/*
Map dimensions do not require malloc() because they only store plain integers, and
the numbers are just copied into an existing variable
*/
void	ft_map_dimensions(t_game *game, char **map)
{
	int	x = 0;
	int	y = 0;

	while (map[y] != NULL)
		y++;
	// Since the map's shape has been validated, the first row's length is valid to be stored
	while (map[0][x] != '\0')
		x++;
	game->map_height = y;
	game->map_width = x;
}
