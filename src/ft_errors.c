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

void    alloc_free(t_list **dir, t_input_data *data)
{
    if (dir || *dir)
    {
        t_info *i;
        t_list *current = *dir;

        while (current)
        {
            i = current->content;
            ft_freenstr(3, i->path, i->inode, i->perm);
            ft_freenstr(3, i->links, i->owner, i->group);
            ft_freenstr(3, i->name, i->link_target, i->date);
            current = current->next;
        }
        ft_lstclear(dir, free);
    }

    if (data->_root_paths)
    {
        free(data->_root_paths);
            data->_root_paths = NULL;
    }
    if (data->_paths)
        freetab((void**)data->_paths, 0);
}