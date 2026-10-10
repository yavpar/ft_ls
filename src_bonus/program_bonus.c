#include "ft_ls_bonus.h"

void reset_width(t_input_data *input)
{
    input->inode_width = 0;
    input->owner_width = 0;
    input->group_width = 0;
    input->size_width = 0;
    input->links_width = 0;
    input->linkpath_width = 0;  
    // input->total = 0;
}

static void clean_input_struct(t_input_data *input)
{
    reset_width(input);
    input->is_r = 0;
    input->is_R = 0;
    input->is_u = 0;
    input->is_d = 0;
    input->is_g = 0;
    input->is_G = 0;
    input->is_a = 0;
    input->is_t = 0;
    input->is_h = 0;
    input->is_l = 0;
    input->is_i = 0;
    input->is_f = 0;
    input->is_error = 0;
    input->is_color = 0;
    input->exit_code = 0;
    input->has_dir = FALSE;
    input->is_flag = 0;
    input->print_count = 0;
    input->dir_count = 0;
    ft_memset(input->_flags, 0, 12);
    input->_root_paths = NULL;
    input->_paths = NULL;
    input->_strrno = NULL;
}

int main(int ac, char **av)
{
    t_input_data input;

    if (ac == 1)
    {
        ft_putstr_fd(C_RED ERR_PARAM, STDERR_FILENO);
        ft_putstr_fd(ERR_USAGE C_RESET, STDERR_FILENO);
        return (1);
    }
    clean_input_struct(&input);
    if (parse_input(av, &input) == FALSE)
    {
        ft_putstr_fd(C_RED, STDERR_FILENO);
        ft_putstr_fd(input._strrno, STDERR_FILENO);
        ft_putstr_fd(C_RESET, STDERR_FILENO);
        free_data(&input);
        return (2);
    }
    ft_ls(&input, ac);
    free_data(&input);
    return (input.exit_code);
}