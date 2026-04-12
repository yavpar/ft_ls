#include "data_structure.h"

static void print_info(t_info *f)
{
    ft_printf(C_BOLD C_BLUE "%s" C_RESET "\n", f->name ? f->name : "(null)");
    ft_printf("  " C_YELLOW "path"      C_RESET " = %s\n", f->path       ? f->path       : "(null)");
    ft_printf("  " C_YELLOW "type"      C_RESET " = %c\n", f->type ? f->type : '?');
    ft_printf("  " C_YELLOW "perm"      C_RESET " = %s\n", f->perm       ? f->perm       : "(null)");
    ft_printf("  " C_YELLOW "inode"     C_RESET " = %s\n", f->inode      ? f->inode      : "(null)");
    ft_printf("  " C_YELLOW "links"     C_RESET " = %s\n", f->links      ? f->links      : "(null)");
    ft_printf("  " C_YELLOW "owner"     C_RESET " = %s\n", f->owner      ? f->owner      : "(null)");
    ft_printf("  " C_YELLOW "group"     C_RESET " = %s\n", f->group      ? f->group      : "(null)");
    ft_printf("  " C_YELLOW "size"      C_RESET " = %d\n", (int)f->st.st_size);
    ft_printf("  " C_YELLOW "mtime"     C_RESET " = %d\n", (int)f->mTime);
    ft_printf("  " C_YELLOW "atime"     C_RESET " = %d\n", (int)f->aTime);
    ft_printf("  " C_YELLOW "has_xattr" C_RESET " = %d\n", f->has_xattr);
    ft_printf("  " C_YELLOW "link_tgt"  C_RESET " = %s\n", f->link_target ? f->link_target : "(none)");
    ft_printf("\n");
}

void print_data_dir(t_list **dir)
{
    t_list  *current;
    t_info  *info;

    if (!dir || !*dir)
        return ;
    current = *dir;
    while (current)
    {
        info = (t_info *)current->content;
        if (info)
            print_info(info);//ft_print_entry()
        current = current->next;
    }
}