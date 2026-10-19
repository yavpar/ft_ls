/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   program_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:48 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:53 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

void reset_width(t_input_data *input)
{
    input->inode_width = 0;
    input->owner_width = 0;
    input->group_width = 0;
    input->size_width = 0;
    input->links_width = 0;
    input->linkpath_width = 0;
    input->major_width = 0;
    input->minor_width = 0; 
    // input->total = 0;
}

static void init_input_struct(t_input_data *input)
{
    reset_width(input);
    input->is_r = 0;
    input->is_rec = 0;
    input->is_a = 0;
    input->is_t = 0;
    input->is_l = 0;
    input->is_h = 0;
    input->is_i = 0;
    input->is_g = 0;
    input->is_G = 0;
    input->is_error = 0;
    input->exit_code = 0;
    input->fatal = 0;
    input->has_dir = FALSE;
    input->is_flag = 0;
    input->print_count = 0;
    input->dir_count = 0;
    ft_memset(input->_flags, 0, 12);
    input->_root_paths = NULL;
    input->_paths = NULL;
}

int main(int ac, char **av)
{
    t_input_data input;
    ft_memset(&input, 0, sizeof(t_input_data));
    init_input_struct(&input);
    if (parse_input(av, &input) == FALSE)
    {
        free_data(&input);
        return (2);
    }
    ft_ls(&input, ac);
    free_data(&input);
    return (input.exit_code);
}
