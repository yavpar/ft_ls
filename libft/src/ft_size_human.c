/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_size_human.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:25:38 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:25:38 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
**  fill_tail — lo que va tras el entero:
**      whole >= 10  ->  solo el sufijo       ("35K")
**      whole < 10   ->  punto, decimal, sufijo ("4.0K")
*/
static void	fill_tail(char *tail, long long whole, long long frac, char unit)
{
	if (whole >= 10)
	{
		tail[0] = unit;
		tail[1] = '\0';
		return ;
	}
	tail[0] = '.';
	tail[1] = '0' + (char)frac;
	tail[2] = unit;
	tail[3] = '\0';
}

/*
**  build_str — arma el string segun la regla de GNU ls -h:
**      whole >= 10  ->  "35K"   (sin decimal, 3 cifras significativas)
**      whole < 10   ->  "4.0K"  (un decimal)
**  Recibe whole y frac con el ceiling del decimo ya aplicado; aqui se
**  propaga si frac llego a 10 y se decide el formato segun whole.
*/
static char	*build_str(long long whole, long long frac, char unit)
{
	char	*s_whole;
	char	*result;
	char	tail[4];

	if (frac >= 10)
	{
		whole += frac / 10;
		frac = frac % 10;
	}
	s_whole = ft_lltoa(whole);
	if (!s_whole)
		return (NULL);
	fill_tail(tail, whole, frac, unit);
	result = ft_strjoin(s_whole, tail);
	free(s_whole);
	return (result);
}

/*
**  pick_unit — elige divisor y sufijo segun el orden de magnitud.
**  Devuelve el divisor y deja el sufijo en *unit.
*/
static long long	pick_unit(long long s, char *unit)
{
	if (s < 1024LL * 1024)
	{
		*unit = 'K';
		return (1024LL);
	}
	if (s < 1024LL * 1024 * 1024)
	{
		*unit = 'M';
		return (1024LL * 1024);
	}
	if (s < 1024LL * 1024 * 1024 * 1024)
	{
		*unit = 'G';
		return (1024LL * 1024 * 1024);
	}
	*unit = 'T';
	return (1024LL * 1024 * 1024 * 1024);
}

/*
**  ft_size_human — convierte bytes al formato humano de GNU ls -h.
**      < 1024   ->  numero crudo, sin sufijo ("512")
**      >= 1024  ->  "4.0K", "35K", "1.2G"...
**  Retorna un string allocado: el caller debe liberarlo.
*/
char	*ft_size_human(off_t size)
{
	long long	s;
	long long	div;
	char		unit;

	s = (long long)size;
	if (s < 1024LL)
		return (ft_lltoa(s));
	div = pick_unit(s, &unit);
	if (s / div >= 10)
		return (build_str((s + div - 1) / div, 0, unit));
	return (build_str(s / div, (s % div * 10 + div - 1) / div, unit));
}
