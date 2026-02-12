#include "libft.h"

int	ft_strlen(const char *str)
{
	int	length;

	if (!str)
		return (0);
	length = 0;
	while (*str != '\0')
	{
		str++;
		length++;
	}
	return (length);
}
