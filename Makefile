NAME = ft_ls

# Directories and Paths
SRC_DIR = ./src
OBJ_DIR = ./obj
INCLUDE = ./include
LIBFT_PATH = ./libft

# Source files
MAIN_FILE =			main.c

# Compiler and Flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror -O1 -g3 -fsanitize=address
RM = rm -f
SMAKE = make --no-print-directory

# Colors
GREEN = \033[1;32m
BEIGE = \033[1;33m
RED = \033[1;31m
BLUE = \033[1;34m
NC = \033[0m


# Sources and Objects
SRC_FILES =	main \
			ft_parse \
			ft_ls \
			ft_errors \
			ft_list_dir \
			ft_cmp_functor \
			ft_print \
			ft_print_name \
			ft_print_size \
			ft_print_date \
			ft_print_group \
			ft_print_inode \
			ft_print_link \
			ft_print_perm \
			ft_print_owner \
			ft_utils_info 

SRC = $(addprefix $(SRC_DIR)/, $(addsuffix .c, $(SRC_FILES)))
OBJ = $(addprefix $(OBJ_DIR)/, $(addsuffix .o, $(SRC_FILES)))

# Libft Library
LIBFT = $(LIBFT_PATH)/libft.a

# Rules
all: ${NAME}

$(NAME): $(LIBFT) $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -L$(LIBFT_PATH) -lft  -o $(NAME) \
	&& echo "$(GREEN)Compilation successful!$(NC)" || echo "$(RED)Compilation failed!$(NC)"

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -I $(INCLUDE) -I $(LIBFT_PATH) -c $< -o $@ || echo "$(RED)Compilation failed on $<$(NC)"

$(LIBFT):
	@$(MAKE) -C $(LIBFT_PATH)

clean:
	@$(RM) -r $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_PATH) clean
	@echo "$(BLUE)Object files cleaned!$(NC)"

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -C $(LIBFT_PATH) fclean
	@echo "$(BLUE)$(NAME) executable files cleaned!$(NC)"

re: fclean all

.PHONY: all clean fclean re
