/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmp_aTime.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:41 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:12 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

int	cmp_atime_desc(void *a, void *b)
{
	t_info	*fa;
	t_info	*fb;

	fa = (t_info *)a;
	fb = (t_info *)b;
	if (fa->st.st_atime == fb->st.st_atime
		&& fa->st.st_atim.tv_nsec == fb->st.st_atim.tv_nsec)
		return (cmp_str(fa->name, fb->name) < 0);
	if (fa->st.st_atime == fb->st.st_atime)
		return (fa->st.st_atim.tv_nsec > fb->st.st_atim.tv_nsec);
	return (fa->st.st_atime > fb->st.st_atime);
}

int	cmp_atime_asc(void *a, void *b)
{
	t_info	*fa;
	t_info	*fb;

	fa = (t_info *)a;
	fb = (t_info *)b;
	if (fa->st.st_atime == fb->st.st_atime
		&& fa->st.st_atim.tv_nsec == fb->st.st_atim.tv_nsec)
		return (cmp_str(fa->name, fb->name) > 0);
	if (fa->st.st_atime == fb->st.st_atime)
		return (fa->st.st_atim.tv_nsec < fb->st.st_atim.tv_nsec);
	return (fa->st.st_atime < fb->st.st_atime);
}
