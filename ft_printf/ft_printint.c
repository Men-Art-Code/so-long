#include "ft_printf.h"

static void	ft_putnbr_fd(int n, int fd)
{
	long	num = n;
	long	index = 0;
	char	str[12];

	if (num == 0)
		write(fd, "0", 1);
	if (num < 0)
	{
		write(fd, "-", 1);
		num *= -1;
	}
	while (num > 0)
	{
		str[index++] = '0' + (num % 10);
		num /= 10;
	}
	while (--index >= 0)
		write(fd, &str[index], 1);
}

int	ft_printint(int nbr)
{
	long	num = nbr;
	int		count = 0;

	if (num == 0)
		return (write(1, "0", 1));
	if (num < 0)
	{
		num *= -1;
		count++;
	}
	while (num > 0)
	{
		num /= 10;
		count++;
	}
	ft_putnbr_fd(nbr, 1);
	return (count);
}
