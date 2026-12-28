NAME = cub3d
CC = cc
RM = rm -f
FLAGS = -Wall -Wextra -Werror -std=c99
OBJDIR = obj

SRCS =	src/exit/Clean.c \
		src/init/InitData.c \
		src/init/InitImg.c \
		src/init/InitPlayer.c \
		src/init/InitMlx.c \
		src/parsing/Cleanup.c \
		src/parsing/Error.c \
		src/parsing/Parser.c \
		src/parsing/Parser_Utils.c \
		src/parsing/Parser_Validate.c \
		src/parsing/ParseImage.c \
		src/parsing/Read_File.c \
		src/parsing/SyntaxChecker.c \
		src/parsing/SyntaxChecks.c \
		src/parsing/DataUtils.c \
		src/parsing/Utils.c \
		src/playermove/InputHandle.c \
		src/playermove/MovePlayer.c \
		src/playermove/PlayerMoveValid.c \
		src/playermove/RotatePlayer.c \
		src/render/Raycast.c \
		src/render/Rendering.c \
		src/render/RenderSetup.c \
		src/render/Texturing.c \
		src/Engine.c \
		src/Time.c \
		src/main.c

OBJS = $(addprefix $(OBJDIR)/, $(SRCS:.c=.o))
LFLAGS = -Llibft -lft
LIBFT = libft
MLX_DIR = mlx_linux
MLX_FLAGS = -L$(MLX_DIR) -lmlx_Linux -L/usr/lib/X11 -lXext -lX11 -lm

all: $(LIBFT) $(MLX) $(NAME)

$(LIBFT):
	@echo "Building libft..."
	@$(MAKE) -C $(LIBFT) --no-print-directory

$(MLX):
	@echo "Building mlx_linux..."
	@$(MAKE) -C $(MLX_DIR) --no-print-directory

$(NAME): $(OBJS)
	@echo "Linking $(NAME)..."
	@$(CC) $(FLAGS) $(OBJS) -o $(NAME) $(LFLAGS) $(MLX_FLAGS)
	@echo "$(NAME) compiled successfully"

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "  CC  $<"
	@$(CC) $(FLAGS) -c $< -o $@

clean:
	@echo "Cleaning objects..."
	@$(RM) -r $(OBJDIR)
	@$(MAKE) clean -C $(LIBFT) --no-print-directory

fclean: clean
	@$(MAKE) fclean -C $(LIBFT) --no-print-directory
	@$(RM) $(NAME)
	@echo "$(NAME) removed"

re: fclean all

.PHONY: all clean fclean re $(LIBFT)
