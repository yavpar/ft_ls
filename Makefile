NAME = ft_ls
NAME_BONUS = ft_ls
# Directories and Paths
SRC_DIR = ./src
OBJ_DIR = ./obj
INCLUDE = ./include
SRC_DIR_BONUS = ./src_bonus
OBJ_DIR_BONUS = ./obj_bonus
INCLUDE_BONUS = ./include_bonus
LIBFT_PATH = ./libft
# Source files
#MAIN_FILE =			main.c
# Compiler and Flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror -O1 -g3 
LDLIBS =
RM = rm -f
SMAKE = make --no-print-directory
# Colors
GREEN = \033[1;32m
BEIGE = \033[1;33m
RED = \033[1;31m
BLUE = \033[1;34m
NC = \033[0m
# Sources and Objects
SRC_FILES =	program \
			ft_parse \
			ft_parse_utils \
			ft_ls \
			ft_errors \
			ft_list_dir \
			ft_list_dir_utils \
			ft_print \
			ft_print_name \
			ft_print_size \
			ft_print_date \
			ft_print_group \
			ft_print_link \
			ft_print_perm \
			ft_print_owner \
			ft_utils_ls \
			ft_cmp_name \
			ft_cmp_aTime \
			ft_cmp_mTime \
			ft_cmp_str \
			ft_set_width \
			ft_clean_data

SRC_FILES_BONUS =	program_bonus \
					ft_parse_bonus \
					ft_parse_utils_bonus \
					ft_ls_bonus \
					ft_errors_bonus \
					ft_list_dir_bonus \
					ft_list_dir_utils_bonus \
					ft_print_bonus \
					ft_print_name_bonus \
					ft_print_size_bonus \
					ft_print_date_bonus \
					ft_print_group_bonus \
					ft_print_inode_bonus \
					ft_print_link_bonus \
					ft_print_perm_bonus \
					ft_print_owner_bonus \
					ft_utils_ls_bonus \
					ft_cmp_name_bonus \
					ft_cmp_aTime_bonus \
					ft_cmp_mTime_bonus \
					ft_cmp_str_bonus \
					ft_set_width_bonus \
					ft_clean_data_bonus

#ft_utils_info 
SRC = $(addprefix $(SRC_DIR)/, $(addsuffix .c, $(SRC_FILES)))
OBJ = $(addprefix $(OBJ_DIR)/, $(addsuffix .o, $(SRC_FILES)))

SRC_BONUS = $(addprefix $(SRC_DIR_BONUS)/, $(addsuffix .c, $(SRC_FILES_BONUS)))
OBJ_BONUS = $(addprefix $(OBJ_DIR_BONUS)/, $(addsuffix .o, $(SRC_FILES_BONUS)))

# Libft Library
LIBFT = $(LIBFT_PATH)/libft.a
# Rules
all: ${NAME}
$(NAME): $(LIBFT) $(OBJ)
	@$(RM) .bonus
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJ) -L$(LIBFT_PATH) -lft $(LDLIBS) \
	&& printf "$(GREEN)Compilation successful!$(NC)\n" || printf "$(RED)Compilation failed!$(NC)\n"

bonus: .bonus
.bonus: $(LIBFT) $(OBJ_BONUS)
	@$(RM) $(NAME)
	@$(CC) $(CFLAGS) -o $(NAME_BONUS) $(OBJ_BONUS) -L$(LIBFT_PATH) -lft $(LDLIBS) \
	&& touch .bonus \
	&& printf "$(GREEN)Bonus compilation successful!$(NC)\n" || printf "$(RED)Compilation failed!$(NC)\n"
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)
$(OBJ_DIR_BONUS):
	@mkdir -p $(OBJ_DIR_BONUS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -I $(INCLUDE) -I $(LIBFT_PATH) -c $< -o $@ || printf "$(RED)Compilation failed on $<$(NC)\n"
$(OBJ_DIR_BONUS)/%.o: $(SRC_DIR_BONUS)/%.c | $(OBJ_DIR_BONUS)
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -I $(INCLUDE_BONUS) -I $(LIBFT_PATH) -c $< -o $@ || printf "$(RED)Compilation failed on $<$(NC)\n"

$(LIBFT):
	@$(MAKE) -C $(LIBFT_PATH)
clean:
	@$(RM) -r $(OBJ_DIR) $(OBJ_DIR_BONUS)
	@$(MAKE) -C $(LIBFT_PATH) clean
	@printf "$(BLUE)Object files cleaned!$(NC)\n"
fclean: clean
	@$(RM) $(NAME) $(NAME_BONUS) .bonus
	@$(MAKE) -C $(LIBFT_PATH) fclean
	@printf "$(BLUE)$(NAME) executable files cleaned!$(NC)\n"
re: fclean all
.PHONY: all bonus clean fclean re
