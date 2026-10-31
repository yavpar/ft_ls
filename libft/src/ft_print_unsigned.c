/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_unsigned.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 13:35:39 by yparthen          #+#    #+#             */
/*   Updated: 2024/03/24 10:24:22 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_print_unsigned(unsigned int u)
{
	char	buf[10];
	int		i;

	if (u == 0)
		return (write(1, "0", 1));
	i = 10;
	while (u > 0)
	{
		buf[--i] = (u % 10) + '0';
		u /= 10;
	}
	return (write(1, buf + i, 10 - i));
}
