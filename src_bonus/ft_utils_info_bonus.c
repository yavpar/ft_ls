/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_info_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:48 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:53 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

static void print_info(t_info *f, int argc)
{
    (void)argc;
    ft_printf(C_BOLD C_BLUE "%s" C_RESET "\n", f->name ? f->name : "(null)");
    ft_printf("  " C_YELLOW "path"      C_RESET " = %s", f->path       ? f->path       : "(null)");
    ft_printf("  " C_YELLOW "type"      C_RESET " = %c", f->type ? f->type : '?');
    ft_printf("  " C_YELLOW "perm"      C_RESET " = %s", f->perm       ? f->perm       : "(null)");
    ft_printf("  " C_YELLOW "inode"     C_RESET " = %s", f->inode      ? f->inode      : "(null)");
    ft_printf("  " C_YELLOW "links"     C_RESET " = %s", f->links      ? f->links      : "(null)");
    ft_printf("  " C_YELLOW "owner"     C_RESET " = %s", f->owner      ? f->owner      : "(null)");
    ft_printf("  " C_YELLOW "group"     C_RESET " = %s", f->group      ? f->group      : "(null)");
    ft_printf("  " C_YELLOW "size"      C_RESET " = %d", (int)f->st.st_size);
    ft_printf("  " C_YELLOW "mtime"     C_RESET " = %d", (int)f->mtime);
    ft_printf("  " C_YELLOW "atime"     C_RESET " = %d", (int)f->atime);
    ft_printf("  " C_YELLOW "has_xattr" C_RESET " = %d", f->has_xattr);
    ft_printf("  " C_YELLOW "link_tgt"  C_RESET " = %s", f->link_target ? f->link_target : "(none)");
    ft_printf("\n\n");
}

void print_data_dir(t_list **dir, int argc, char *path)
{
    t_list  *current;
    t_info  *info;

    if (!dir || !*dir)
        return ;
    current = *dir;
    while (current)
    {
        if (argc > 2)
            ft_printf("%s:\n", path);
        info = (t_info *)current->content;
        if (info)
            print_info(info, argc);//ft_print_dir()
        current = current->next;
    }
}
