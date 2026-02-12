#include "ft_printf.h"

int	ft_printstr(char *s)
{
	int	index;

	if (!s)
		return (write(1, "(null)", 6));
	index = 0;
	while (s[index] != '\0')
	{
		write(1, &s[index], 1);
		index++;
	}
	return (index);
}
