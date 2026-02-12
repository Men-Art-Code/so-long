#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	char	*index;

	if (!s)
		return ;
	index = (char *)s;
	while (n > 0)
	{
		*index = 0;
		index++;
		n--;
	}
}
