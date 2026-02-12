NAME        = libftprintf.a

CC          = cc
CFLAGS      = -Wall -Wextra -Werror
AR          = ar
ARFLAGS     = rcs
RM          = rm -rf

MK_DIR	= mkdir -p

SRC_DIR     = src
OBJ_DIR     = obj
SRC         = ft_printchar.c ft_printstr.c ft_printptr.c \
              ft_printint.c ft_printunsignedint.c ft_printhex.c \
              ft_printf.c

SRCS        = $(addprefix $(SRC_DIR)/, $(SRC))
OBJS        = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

VPATH       = $(SRC_DIR)

$(OBJ_DIR)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ_DIR) $(OBJS)
	$(AR) $(ARFLAGS) $(NAME) $(OBJS)

$(OBJ_DIR):
	$(MK_DIR) $(OBJ_DIR)

clean:
	$(RM) $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
