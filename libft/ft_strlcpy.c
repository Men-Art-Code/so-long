#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	unsigned int	index;

	if (!src)
		return (0);
	if (!dst && dstsize > 0)
		return (0);
	index = 0;
	if (dstsize > 0)
	{
		while (src[index] != '\0' && dstsize - 1 > index)
		{
			dst[index] = src[index];
			index++;
		}
		dst[index] = '\0';
	}
	while (src[index] != '\0')
		index++;
	return (index);
}
