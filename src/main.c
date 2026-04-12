#include "data_structure.h"

int main(int ac, char **av)
{
    t_input_data _input = {0};

    if (ac == 1)
    {
        ft_putstr_fd(C_RED "ft_ls: Error: not enough parameters\n", 2);
        ft_putstr_fd("Usage: ft_ls [-lrtR] [file ...]\n" C_RESET, 2);
        return (1);
    }
    parse_input(av, &_input);

    ft_ls(&_input);
    
    return (0);
}