/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_array.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:16:17 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:16:18 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*freetab(void **s, int size_s)
{
	int	k;

	if (s)
	{
		k = 0;
		if (size_s < 0)
		{
			while (s[k])
			{
				ft_free(s[k]);
				k++;
			}
		}
		else
		{
			while (k < size_s)
			{
				ft_free(s[k]);
				k++;
			}
		}
		ft_free(s);
	}
	return (NULL);
}

void	ft_free(void *data)
{
	if (data)
		free(data);
	data = NULL;
}
