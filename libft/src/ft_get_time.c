/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_time.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:19:03 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:19:03 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <time.h>

/*
**  ft_get_time — format a time_t to a ls format
**
**  Rule of ls:
**      new file  (less than 6 month)		→  "Apr  3 18:31"
**      old file  (more than 6 month)		→  "Apr  3  2024"
**
**  ctime() return always a string of 26 bytes like:
**  "Thu Apr  3 18:31:42 2026\n"
**   0123456789012345678901234
**
**  hints index:
**      [4..7]   → month   "Apr "
**      [8..9]   → day     " 3"
**      [11..15] → hour    "18:31"
**      [20..23] → year	   "2026"
**
**  Return: a allocated string
*/
char	*ft_get_time(time_t t)
{
	time_t	now;
	char	*full;
	char	*month_day;
	char	*detail;
	char	*result;

	now = time(NULL);
	full = ctime(&t);
	if (!full)
		return (NULL);
	month_day = ft_substr(full, 4, 7);
	if (!month_day)
		return (NULL);
	if (now - t > 15552000)
		detail = ft_substr(full, 19, 5);
	else
		detail = ft_substr(full, 11, 5);
	if (!detail)
	{
		free(month_day);
		return (NULL);
	}
	result = ft_strjoin(month_day, detail);
	ft_freenstr(2, month_day, detail);
	return (result);
}
