/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmp_mTime_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:47 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:49 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

int	cmp_mtime_desc(void *a, void *b)
{
	t_info	*fa;
	t_info	*fb;

	fa = (t_info *)a;
	fb = (t_info *)b;
	if (fa->st.st_mtime == fb->st.st_mtime
		&& fa->st.st_mtim.tv_nsec == fb->st.st_mtim.tv_nsec)
		return (cmp_str(fa->name, fb->name) < 0);
	if (fa->st.st_mtime == fb->st.st_mtime)
		return (fa->st.st_mtim.tv_nsec > fb->st.st_mtim.tv_nsec);
	return (fa->st.st_mtime > fb->st.st_mtime);
}

int	cmp_mtime_asc(void *a, void *b)
{
	t_info	*fa;
	t_info	*fb;

	fa = (t_info *)a;
	fb = (t_info *)b;
	if (fa->st.st_mtime == fb->st.st_mtime
		&& fa->st.st_mtim.tv_nsec == fb->st.st_mtim.tv_nsec)
		return (cmp_str(fa->name, fb->name) > 0);
	if (fa->st.st_mtime == fb->st.st_mtime)
		return (fa->st.st_mtim.tv_nsec < fb->st.st_mtim.tv_nsec);
	return (fa->st.st_mtime < fb->st.st_mtime);
}
