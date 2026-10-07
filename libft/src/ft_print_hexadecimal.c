/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hexadecimal.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/29 12:52:11 by yparthen          #+#    #+#             */
/*   Updated: 2024/03/24 10:23:22 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_print_hexa_iter(unsigned long long x, t_flags *flags)
{
	char	buf[16];
	char	*base;
	int		i;

	if (flags->type == 'X')
		base = "0123456789ABCDEF";
	else
		base = "0123456789abcdef";
	i = 16;
	while (x > 0)
	{
		buf[--i] = base[x % 16];
		x /= 16;
	}
	return (write(1, buf + i, 16 - i));
}

int	ft_print_hex(unsigned long long x, t_flags *flags)
{
	int	k;

	k = 0;
	if (x == 0)
		return (ft_putchar('0'));
	if (flags->hash == 1)
	{
		if (flags->type == 'X')
			k += write(1, "0X", 2);
		else
			k += write(1, "0x", 2);
	}
	k += ft_print_hexa_iter(x, flags);
	return (k);
}
