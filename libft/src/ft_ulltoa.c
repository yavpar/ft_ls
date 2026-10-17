/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ulltoa.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:27:09 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:27:09 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "libft.h"

static int size_ull(unsigned long long n)
{
    int n_size;

    n_size = 1;
    while (n > 9)
    {
        n /= 10;
        n_size++;
    }
    return (n_size);
}

char *ft_ulltoa(unsigned long long n)
{
    int len;
    char *ret;

    len = size_ull(n);
    ret = ft_calloc(len + 1, sizeof(char));
    if (!ret)
        return (NULL);
    ret[len--] = '\0';
    while (len > -1)
    {
        ret[len--] = (n % 10) + '0';
        n /= 10;
    }
    return (ret);
}
