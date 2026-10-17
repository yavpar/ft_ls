/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_wc.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:27:22 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:27:22 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_wc(char *s)
{
	int	state;
	int	out;
	int	in;
	int	wc;

	out = 0;
	wc = 0;
	in = 1;
	state = out;
	if (!s)
		return (0);
	while (*s)
	{
		if (*s == ' ' || *s == '\t' || *s == '\n')
			state = out;
		else if (state == out)
		{
			state = in;
			wc++;
		}
		s++;
	}
	return (wc);
}
