#include "libft.h"

int	ft_count(const char *str, char c)
{
	int		words;
	t_bool	inside_word;

	if (!str)
		return (0);
	words = 0;
	while (*str != '\0')
	{
		inside_word = FALSE;
		while (*str != '\0' && *str == c)
			str++;
		while (*str != '\0' && *str != c)
		{
			if (!inside_word)
			{
				inside_word = TRUE;
				words++;
			}
			str++;
		}
	}
	return (words);
}

int	ft_fill(char **words, const char *str, char c)
{
	char		*current;
	const char	*initial;
	size_t		length;
	size_t		size;

	if (!str)
		return (0);
	size = 0;
	while (*str != '\0')
	{
		while (*str != '\0' && *str == c)
			str++;
		initial = str;
		length = 0;
		while (*str != '\0' && *str != c && ++length)
			str++;
		if (length > 0)
		{
			current = (char *)malloc(sizeof(char) * (length + 1));
			if (!current)
				return (ft_free_fill(words, size));
			ft_strlcpy(current, initial, length + 1);
			words[size++] = current;
		}
	}
	words[size++] = NULL;
	return (0);
}

int	ft_free_fill(char **words, int length)
{
	while (--length >= 0)
		free(words[length]);
	free (words);
	return (-1);
}

char	**ft_split(const char *str, char c)
{
	char			**result;
	unsigned int	words;

	if (!str)
		return (NULL);
	words = ft_count(str, (char)c);
	result = malloc(sizeof(char *) * (words + 1));
	if (!result)
		return (NULL);
	if (ft_fill(result, str, (char)c))
		return (NULL);
	return (result);
}

