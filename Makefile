NAME	= so_long

CC		= cc
CFLAGS	= -Wall -Wextra -Werror

# Allow paths to the header files that are used
CPPFLAGS	= -I libft -I ft_printf -I MLX42/include

# Detect the current system
UNAME_SYS	:= $(shell uname -s)

# This indicates the libraries to link (required by MLX42)
ifeq	($(UNAME_SYS),Linux)
LDLIBS	= -ldl -lglfw -pthread -lm
endif

# Link against Homebrew libraries for both Intel and Apple Silicon Macs
ifeq	($(UNAME_SYS),Darwin)
LDLIBS	= -L$(HOME)/.brew/lib -L/opt/homebrew/lib -lglfw -framework Cocoa -framework OpenGL -framework IOKit
endif

RM	= rm -rf
MK	= make -C

# cmake is used as MLX42 is built using this command
CMK = cmake

# -p prevents error if the directory already exists
MK_DIR	= mkdir -p

# The source and object files live in src and obj directories respectively
SRC_DIR	= src
OBJ_DIR = obj
SRC		= main.c read_map.c map_check.c \
		  map_path_check.c init_game_textures.c \
		  keybinds.c misc.c

LIBFT_DIR	= libft
FT_PRINTF_DIR	= ft_printf
MLX42_DIR	= MLX42

LIBFT	= ${LIBFT_DIR}/libft.a
FT_PRINTF	= ${FT_PRINTF_DIR}/libftprintf.a
MLX42	= ${MLX42_DIR}/build/libmlx42.a

# addprefix means src/ will be added in front of all source files
SRCS	= $(addprefix $(SRC_DIR)/, $(SRC))

# src/file_name.c becomes obj/file_name.o which is stored separately
OBJS	= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Tell Make if .c files can not be detected, look inside src/
VPATH	= $(SRC_DIR)

# Compile .c files into .o files
# $< are the input files and $@ are the output files
$(OBJ_DIR)/%.o: %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

# When Make is run, it builds the executable file (so_long)
all: $(NAME)

$(LIBFT):
	$(MK) $(LIBFT_DIR)

$(FT_PRINTF):
	$(MK) $(FT_PRINTF_DIR)

$(MLX42):
	$(CMK) -B $(MLX42_DIR)/build $(MLX42_DIR)
	$(CMK) --build $(MLX42_DIR)/build

# The executable file depends on:
# The obj files and directory exist;
# All libraries are successfully built
$(NAME): $(OBJ_DIR) $(OBJS) $(LIBFT) $(FT_PRINTF) $(MLX42)
	$(CC) $(OBJS) $(LIBFT) $(FT_PRINTF) $(MLX42) $(LDLIBS) -o $(NAME)

$(OBJ_DIR):
	$(MK_DIR) $(OBJ_DIR)

clean:
	$(RM) $(OBJ_DIR)
	-$(MK) ${LIBFT_DIR} clean
	-$(MK) ${FT_PRINTF_DIR} clean
	$(RM) ${MLX42_DIR}/build clean

fclean: clean
	$(RM) $(NAME)
	-$(MK) $(LIBFT_DIR) fclean
	-$(MK) $(FT_PRINTF_DIR) fclean
	$(RM) $(MLX42_DIR)/build fclean

re: fclean all

# Not real files, always run them when requested
.PHONY: all clean fclean re
