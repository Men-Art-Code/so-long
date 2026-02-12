#include "ft_printf.h"

int	ft_printptr(unsigned long nbr)
{
	unsigned long	count = 0;
	int				index = 0;
	char			*base = "0123456789abcdef";
	char			str[19];

	if (nbr == 0)
		return (ft_printstr(NULLPTR));
	count += write(1, "0x", 2);
	while (nbr > 0)
	{
		str[index++] = base[nbr % 16];
		nbr /= 16;
	}
	while (--index >= 0)
		count += write(1, &str[index], 1);
	return (count);
}
