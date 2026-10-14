/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmp_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:42 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:13 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static int	skip_punct(char **s)
{
	while (**s && !ft_isalnum((unsigned char)**s))
		(*s)++;
	return (**s != '\0');
}

/*
**  primera pasada: solo alfanumericos, sin distinguir mayusculas
*/
static int	cmp_alnum(char *a, char *b)
{
	int	ca;
	int	cb;

	while (1)
	{
		skip_punct(&a);
		skip_punct(&b);
		if (!*a || !*b)
			return ((*a != '\0') - (*b != '\0'));
		ca = ft_tolower((unsigned char)*a);
		cb = ft_tolower((unsigned char)*b);
		if (ca != cb)
			return (ca - cb);
		a++;
		b++;
	}
}

/*
**  weight — categoria de un caracter segun LC_COLLATE (en_US.UTF-8):
**  puntuacion < digitos < letras. El orden ASCII no vale aqui:
**  '_' (95) va ANTES que 'D' (68) para el locale, aunque sea mayor en ASCII.
*/
static int	weight(unsigned char c)
{
	if (c == '\0')
		return (0);
	if (!ft_isalnum(c))
		return (1);
	if (ft_isdigit(c))
		return (2);
	return (3);
}

/*
**  cmp_str — dos niveles, como GNU ls:
**  1) alfanumericos sin distinguir caso (ignora la puntuacion)
**  2) si empatan, desempata por categoria y luego por valor
*/
int	cmp_str(char *a, char *b)
{
	int	diff;

	diff = cmp_alnum(a, b);
	if (diff != 0)
		return (diff);
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	if (weight((unsigned char)*a) != weight((unsigned char)*b))
		return (weight((unsigned char)*a) - weight((unsigned char)*b));
	if (ft_tolower((unsigned char)*a) == ft_tolower((unsigned char)*b))
		return ((unsigned char)*b - (unsigned char)*a);
	return ((unsigned char)*a - (unsigned char)*b);
}
// int	cmp_str(char *a, char *b)
// {
// 	int	diff;

// 	diff = cmp_alnum(a, b);
// 	if (diff != 0)
// 		return (diff);
// 	while (*a && *a == *b)
// 	{
// 		a++;
// 		b++;
// 	}
// 	if (weight((unsigned char)*a) != weight((unsigned char)*b))
// 		return (weight((unsigned char)*a) - weight((unsigned char)*b));
// 	return ((unsigned char)*a - (unsigned char)*b);
// }

// 			MISMA FUNCION EN BONUS. HAY QUE CAMBIAR BONUS POR LA CORRECTA
// static int	skip_punct(char **s)
// {
// 	while (**s && !ft_isalnum((unsigned char)**s))
// 		(*s)++;
// 	return (**s != '\0');
// }

// /*
// **  primera pasada: solo alfanumericos, sin distinguir mayusculas
// */
// static int	cmp_alnum(char *a, char *b)
// {
// 	int	ca;
// 	int	cb;

// 	while (1)
// 	{
// 		skip_punct(&a);
// 		skip_punct(&b);
// 		if (!*a || !*b)
// 			return ((*a != '\0') - (*b != '\0'));
// 		ca = ft_tolower((unsigned char)*a);
// 		cb = ft_tolower((unsigned char)*b);
// 		if (ca != cb)
// 			return (ca - cb);
// 		a++;
// 		b++;
// 	}
// }

// int	cmp_str(char *a, char *b)
// {
// 	int	diff;

// 	diff = cmp_alnum(a, b);
// 	if (diff != 0)
// 		return (diff);
// 	while (*a && *a == *b)          /* desempate: cadena completa */
// 	{
// 		a++;
// 		b++;
// 	}
// 	return ((unsigned char)*a - (unsigned char)*b);
// }
