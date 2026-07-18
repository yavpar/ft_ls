#include "data_structure.h"

int main(int ac, char **av)
{
    t_input_data _input = {0};

    if (ac == 1)
    {
        ft_putstr_fd(C_RED "ft_ls: Error: not enough parameters\n", STDERR_FILENO);
        ft_putstr_fd("Usage: ft_ls [-lrtR] [file ...]\n" C_RESET, STDERR_FILENO);
        return (1);
    }
    if (parse_input(av, &_input))
    {
        ft_putstr_fd(C_RED, STDERR_FILENO);
        ft_putstr_fd(_input._strrno, STDERR_FILENO);
        ft_putstr_fd(C_RESET, STDERR_FILENO);
        free_data(&_input);
        return (2);
    }
    ft_ls(&_input, ac);
    return (0);
}