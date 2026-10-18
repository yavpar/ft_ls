/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_errors.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:42 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:13 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static void	print_err(char *prefix, char *path, int _errno)
{
	ft_putstr_fd(PROG_NAME, STDERR_FILENO);
	ft_putstr_fd(prefix, STDERR_FILENO);
	ft_putstr_fd(path, STDERR_FILENO);
	ft_putstr_fd("': ", STDERR_FILENO);
	ft_putstr_fd(strerror(_errno), STDERR_FILENO);
	ft_putstr_fd("\n", STDERR_FILENO);
}

int	err_in_readdir(t_info *f, t_list *target, t_list **ldir, DIR *dir )
{
	clear_entry(f);
	if (target)
		free(target);
	alloc_free(ldir, NULL, NULL);
	closedir(dir);
	return (1);
}

void	opendir_error(char *path, int _errno)
{
	print_err(": cannot open directory '", path, _errno);
}

void	access_error(char *path, int _errno)
{
	print_err(": cannot access '", path, _errno);
}

/*
**  mem_error — marca el fallo de memoria y lo propaga.
**  fatal corta los bucles de recorrido; exit_code llega hasta main.
*/
int	mem_error(t_input_data *data)
{
	ft_putstr_fd(PROG_NAME ": memory exhausted\n", STDERR_FILENO);
	data->exit_code = 2;
	data->fatal = 1;
	return (1);
}
