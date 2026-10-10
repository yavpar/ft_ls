#include "ft_ls_bonus.h"

static void print_err(char *prefix, char *path, int _errno)
{
    ft_putstr_fd(PROG_NAME, STDERR_FILENO);
    ft_putstr_fd(prefix, STDERR_FILENO);
    ft_putstr_fd(path, STDERR_FILENO);
    ft_putstr_fd("': ", STDERR_FILENO);
    ft_putstr_fd(strerror(_errno), STDERR_FILENO);
    ft_putstr_fd("\n", STDERR_FILENO);
}

int     err_in_readdir(t_info *f_info, t_list *target, t_list **lst_dir, DIR *dir )
{
    if (f_info)
        free(f_info);
    if (target)
        free(target);
    alloc_free(lst_dir, NULL, NULL);
    closedir(dir);
    return (1);
}

void    opendir_error(char *path, int _errno)
{
    print_err(": cannot open directory '", path, _errno);
}

void    access_error(char *path, int _errno)
{
    print_err(": cannot access '", path, _errno);
}

int parse_error(int n, char *str, ...)
{
	va_list arg;
	int i;

	va_start(arg, str);
	i = 0;
    ft_putstr_fd(C_RED, STDERR_FILENO);
	while (i < n)
	{
		if (i == 0)
			ft_putstr_fd(str, STDERR_FILENO);
		else
			ft_putstr_fd(va_arg(arg, char *), STDERR_FILENO);
		i++;
	}
    ft_putstr_fd(C_RESET, STDERR_FILENO);
	va_end(arg);
	return (FALSE);
}