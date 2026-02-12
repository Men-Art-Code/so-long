#ifndef LIBFT_H
# define LIBFT_H

# include <stdlib.h>
# include <unistd.h>

typedef	enum e_bool
{
	FALSE,
	TRUE
}	t_bool;

void			ft_bzero(void *s, size_t n);
char			*ft_strchr(const char *s, int c);
int				ft_strlen(const char *str);
size_t			ft_strlcpy(char *dst, const char *src, size_t dstsize);
int				ft_count(const char *str, char c);
int				ft_fill(char **words, const char *str, char c);
int				ft_free_fill(char **words, int length);
char			**ft_split(const char *str, char c);


#endif

