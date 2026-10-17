/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnjoin.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:26:45 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:26:45 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*	THIS FUNCTION CONCATENATE SEVERALS STRINGS	*/
/*	join all n char * and return the complete string */
static void	ft_concat(int n, char *str, char *ret, va_list arg)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	j = 0;
	while (i < n)
	{
		if (i == 0)
			tmp = str;
		else
			tmp = va_arg(arg, char *);
		while (*tmp)
			ret[j++] = *tmp++;
		i++;
	}
	ret[j] = '\0';
}

char	*ft_strnjoin(int n, char *str, ...)
{
	va_list	arg;
	va_list	arg_copy;
	int		i;
	char	*ret;
	int		len;

	va_start(arg, str);
	va_copy(arg_copy, arg);
	i = 0;
	len = 0;
	while (i < n)
	{
		if (i == 0)
			len += ft_strlen(str);
		else
			len += ft_strlen(va_arg(arg, char *));
		i++;
	}
	va_end(arg);
	ret = ft_calloc(len + 1, sizeof(char));
	if (!ret)
		return (va_end(arg_copy), NULL);
	ft_concat(n, str, ret, arg_copy);
	va_end(arg_copy);
	return (ret);
}
