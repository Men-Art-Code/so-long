#include "ft_printf.h"

int	ft_printhex(unsigned int nbr, const char letterCase)
{
	unsigned int	count = 0;
	int				index = 0;
	char			*base;
	char			str[17];

	if (nbr == 0)
		return (write(1, "0", 1));
	if (letterCase == 'x')
		base = "0123456789abcdef";
	else if (letterCase == 'X')
		base = "0123456789ABCDEF";
	while (nbr > 0)
	{
		str[index++] = base[nbr % 16];
		nbr /= 16;
	}
	while (--index >= 0)
		count += write(1, &str[index], 1);
	return (count);
}
