#include "ft_printf.h"

int	ft_formatter(char specifier, va_list ap)
{
	int	count = 0;

	if (specifier == 'c')
		count += ft_printchar(va_arg(ap, int));
	else if (specifier == 's')
		count += ft_printstr(va_arg(ap, char *));
	else if (specifier == 'p')
		count += ft_printptr(va_arg(ap, unsigned long));
	else if (specifier == 'd' || specifier == 'i')
		count += ft_printint(va_arg(ap, int));
	else if (specifier == 'u')
		count += ft_printunsignedint(va_arg(ap, unsigned int));
	else if (specifier == 'x' || specifier == 'X')
		count += ft_printhex(va_arg(ap, unsigned int), specifier);
	else
		count += write(1, &specifier, 1);
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		result = 0;

	va_start(ap, format);
	while (*format != '\0')
	{
		if (*format == '%')
		{
			format++;
			if (*format != '\0')
				result += ft_formatter(*format, ap);
			else
				break ;
		}
		else
		{
			write(1, format, 1);
			result += 1;
		}
		format++;
	}
	va_end(ap);
	return (result);
}
