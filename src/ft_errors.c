#include "data_structure.h"

void	syscall_error(char *s, int _errno)
{
	ft_putstr_fd(PROG_NAME, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	ft_putstr_fd(s, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	ft_putstr_fd(strerror(_errno), STDERR_FILENO);
	ft_putstr_fd("\n", STDERR_FILENO);
    exit(_errno);
}

void opendir_error(char *path, int _errno)
{
   	ft_putstr_fd(PROG_NAME, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	ft_putstr_fd(path, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	ft_putstr_fd(strerror(_errno), STDERR_FILENO);
	ft_putstr_fd("\n", STDERR_FILENO); 
}

int err_in_readdir(t_info *f_info, t_list *target, t_list **lst_dir, DIR *dir )
{
    if (f_info)
        free(f_info);
    if (target)
        free(target);
    alloc_free(lst_dir, NULL, NULL);
    closedir(dir);
    return (1);
}

void free_data(t_input_data *input)
{
    if (input->_root_paths)
    {
        free(input->_root_paths);
        input->_root_paths = NULL;
    }
    if (input->_paths)
        freetab((void**)input->_paths, 0);
    if (input->_strrno)
    {
        free(input->_strrno);
        input->_strrno = NULL;
    }
}

void clear_list(t_list **list)
{
    t_info *i;
    t_list *current = *list;

    if (list == NULL || *list == NULL)
        return ;
    while (current)
    {
        i = (t_info *)current->content;
        ft_freenstr(4, i->path, i->inode, i->perm, i->size);
        ft_freenstr(4, i->links, i->owner, i->group, i->has_xattr);
        ft_freenstr(4, i->name, i->link_target, i->date, i->has_acl);
        current = current->next;
    }
    ft_lstclear(list, free);  
}

void    alloc_free(t_list **dir, t_list **files, t_input_data *input)
{
    if (dir != NULL || *dir != NULL)
        clear_list(dir);
    if (files != NULL || *files != NULL)
        clear_list(files);
    if (input != NULL)
        free_data(input);
}