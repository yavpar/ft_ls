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
**  ft_get_time — formatea un time_t al formato de ls -l
**
**  Regla de ls:
**      archivo reciente  (menos de 6 meses)  →  "Apr  3 18:31"
**      archivo antiguo   (mas de 6 meses)    →  "Apr  3  2024"
**
**  ctime() retorna siempre este formato de 26 chars:
**  "Thu Apr  3 18:31:42 2026\n"
**   0123456789012345678901234
**
**  Indices utiles:
**      [4..7]   → mes   "Apr "
**      [8..9]   → dia   " 3"
**      [11..15] → hora  "18:31"
**      [20..23] → año   "2026"
**
**  Retorna: string allocado — el caller debe hacer free()
*/
/* time_t   now;         tiempo actual en segundos desde epoch */
/*  char    *full;       string completo retornado por ctime: 26 chars */
/*  char    *month_day;  "Apr  3 " — chars [4..10] */
/*  char    *detail;     hora "18:31" o año " 2026" segun antiguedad */
/*  char    *result;     string final a retornar */
/*                                                                      */
/*                  algoritmo                                           */
/* obtenemos el tiempo actual */
/* convertimos time_t a string legible */
/* extraemos "Apr  3 " (7 chars) */
/* mas de 6 meses (60*60*24*30*6) */
/* extraemos " 2026" (5 chars) */
/* extraemos "18:31" (5 chars) */
/* strjoin "Apr  3 18:31" o "Apr  3  2026" */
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
