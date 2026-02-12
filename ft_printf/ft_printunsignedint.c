#include "ft_printf.h"

int	ft_printunsignedint(unsigned int nbr)
{
	int		count = 0;
	int		index = 0;
	char	str[11];

	if (nbr == 0)
	{
		return (write(1, "0", 1));
	}
	while (nbr > 0)
	{
		str[index++] = '0' + (nbr % 10);
		nbr /= 10;
	}
	while (--index >= 0)
		count += write(1, &str[index], 1);
	return (count);
}
