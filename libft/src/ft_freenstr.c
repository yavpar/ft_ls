/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_freenstr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/13 14:52:38 by yparthen          #+#    #+#             */
/*   Updated: 2024/12/09 19:17:24 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// free all strings up to n number
void	ft_freenstr(int n, void *str, ...)
{
	va_list	args;
	int		i;
	void	*ptr;

	va_start(args, str);
	i = 0;
	while (i < n && n != 0)
	{
		if (i == 0)
		{
			if (str)
				free(str);
			str = NULL;
		}
		else
		{
			ptr = va_arg(args, void *);
			if (ptr)
				free(ptr);
			ptr = NULL;
		}
		i++;
	}
}
