# ==== Compiler & Flags ====
NAME		= so_long
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
RM			= rm -f

# ==== Directories ====
SRC_DIR		= src
LIBFT_DIR	= libft
MLX_DIR		= minilibx-linux
GNL_DIR		= get_next_line

# ==== Source Files ====
SRCS = main.c \
       $(SRC_DIR)/map.c \
       $(SRC_DIR)/utils.c \
       $(SRC_DIR)/validation.c \
       $(SRC_DIR)/path_validation.c \
       $(SRC_DIR)/handle_key.c \
       $(GNL_DIR)/get_next_line.c \
       $(GNL_DIR)/get_next_line_utils.c

OBJS = $(SRCS:.c=.o)

# ==== Libs ====
LIBFT_A	= $(LIBFT_DIR)/libft.a
MLX_A	= $(MLX_DIR)/libmlx.a

# ==== Includes ====
INCLUDES = -I$(SRC_DIR) -I$(LIBFT_DIR) -I$(MLX_DIR) -I$(GNL_DIR)


# ==== Final Linking ====
all: $(NAME)

$(NAME): $(LIBFT_A) $(MLX_A) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT_A) $(MLX_A) -o $(NAME) -lXext -lX11 -lm

# ==== Compile Libft ====
$(LIBFT_A):
	make -C $(LIBFT_DIR)

# ==== Compile Minilibx ====
$(MLX_A):
	make -C $(MLX_DIR)

# ==== Compilation Rule ====
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# ==== Cleaning ====
clean:
	$(RM) $(OBJS)
	make clean -C $(LIBFT_DIR)
	make clean -C $(MLX_DIR)
	make clean -C $(GNL_DIR)


fclean: clean
	$(RM) $(NAME)
	make fclean -C $(LIBFT_DIR)
	make fclean -C $(GNL_DIR)


re: fclean all

.PHONY: all clean fclean re
