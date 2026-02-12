#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

# ifdef __linux__
#  define NULLPTR "(nil)"
# elif __APPLE__
#  define NULLPTR "0x0"
# endif

int	ft_printf(const char *format, ...);
int	ft_formatter(char specifier, va_list ap);
int	ft_printchar(char c);
int	ft_printstr(char *s);
int	ft_printptr(unsigned long nbr);
int	ft_printint(int nbr);
int	ft_printunsignedint(unsigned int nbr);
int	ft_printhex(unsigned int nbr, const char letterCase);

#endif