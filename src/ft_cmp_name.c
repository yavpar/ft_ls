/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmp_name.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:42 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:13 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

int	cmp_name_asc(void *a, void *b)
{
	t_info	*fa;
	t_info	*fb;

	fa = (t_info *)a;
	fb = (t_info *)b;
	return (cmp_str(fa->name, fb->name) < 0);
}

int	cmp_name_desc(void *a, void *b)
{
	t_info	*fa;
	t_info	*fb;

	fa = (t_info *)a;
	fb = (t_info *)b;
	return (cmp_str(fa->name, fb->name) > 0);
}
