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
**  ft_size_human — convierte bytes a string legible
**  Umbrales:
**      < 1024              → "512B"
**      < 1024^2            → "1.0K"
**      < 1024^3            → "3.4M"
**      < 1024^4            → "2.1G"
**      >= 1024^4           → "1.2T"
**
**  Formato: una cifra decimal si hay decimales, sin punto si es entero exacto
**  Retorna: string allocado con malloc — el caller debe hacer free()
*/

// static char *build_str(long long whole, long long frac, char unit)
// {
//     char    *s_whole;
//     char    *result;
//     char    unit_str[2];

//     unit_str[0] = unit;
//     unit_str[1] = '\0';
//     s_whole = ft_itoa((int)whole);
//     if (!s_whole)
//         return (NULL);
//     if (frac == 0)
//         result = ft_strnjoin(2, s_whole, unit_str);
//     else
//     {
//         char frac_str[4];
//         frac_str[0] = '.';
//         frac_str[1] = '0' + (char)frac;
//         frac_str[2] = '\0';
//         result = ft_strnjoin(3, s_whole, frac_str, unit_str);
//     }
//     free(s_whole);
//     return (result);
// }

// char    *ft_size_human(off_t size)
// {
//     long long   s;
//     long long   whole;
//     long long   frac;

//     s = (long long)size;
//     if (s < 1024LL)
//         return (build_str(s, 0, 'B'));
//     if (s < 1024LL * 1024)
//     {
//         whole = s / 1024;
//         frac = (s % 1024) * 10 / 1024;
//         return (build_str(whole, frac, 'K'));
//     }
//     if (s < 1024LL * 1024 * 1024)
//     {
//         whole = s / (1024LL * 1024);
//         frac = (s % (1024LL * 1024)) * 10 / (1024LL * 1024);
//         return (build_str(whole, frac, 'M'));
//     }
//     if (s < 1024LL * 1024 * 1024 * 1024)
//     {
//         whole = s / (1024LL * 1024 * 1024);
//         frac = (s % (1024LL * 1024 * 1024)) * 10 / (1024LL * 1024 * 1024);
//         return (build_str(whole, frac, 'G'));
//     }
//     whole = s / (1024LL * 1024 * 1024 * 1024);
//     frac = (s % (1024LL * 1024 * 1024 * 1024)) * 10 / (1024LL * 1024 * 1024 * 1024);
//     return (build_str(whole, frac, 'T'));
// }

/*
**  build_str — arma el string segun la regla de GNU ls -h:
**      whole >= 10  ->  "35K"   (sin decimal, max 3 cifras significativas)
**      whole < 10   ->  "4.0K"  (un decimal)
**  Recibe whole y frac ya con el ceiling del decimo aplicado; aqui se
**  propaga si frac llego a 10 y se decide el formato segun whole.
*/
static char *build_str(long long whole, long long frac, char unit)
{
    char    *s_whole;
    char    *result;
    char    tail[4];

    if (frac >= 10)
    {
        whole += frac / 10;
        frac = frac % 10;
    }
    s_whole = ft_lltoa(whole);
    if (!s_whole)
        return (NULL);
    if (whole >= 10)
    {
        tail[0] = unit;
        tail[1] = '\0';
    }
    else
    {
        tail[0] = '.';
        tail[1] = '0' + (char)frac;
        tail[2] = unit;
        tail[3] = '\0';
    }
    result = ft_strjoin(s_whole, tail);
    free(s_whole);
    return (result);
}

char    *ft_size_human(off_t size)
{
    long long   s;
    long long   div;
    char        unit;

    s = (long long)size;
    if (s < 1024LL)
        return (ft_lltoa(s));
    if (s < 1024LL * 1024)
    {
        div = 1024LL;
        unit = 'K';
    }
    else if (s < 1024LL * 1024 * 1024)
    {
        div = 1024LL * 1024;
        unit = 'M';
    }
    else if (s < 1024LL * 1024 * 1024 * 1024)
    {
        div = 1024LL * 1024 * 1024;
        unit = 'G';
    }
    else
    {
        div = 1024LL * 1024 * 1024 * 1024;
        unit = 'T';
    }
    if (s / div >= 10)
        return (build_str((s + div - 1) / div, 0, unit));
    return (build_str(s / div, (s % div * 10 + div - 1) / div, unit));
}


// static char *build(long long whole, long long frac, char u)
// {
//     char *w;
//     char frac_str[4];
//     char *res;

//     w = ft_lltoa(whole);
//     if (whole >= 10 || u == 'x')     // >= 10: sin decimal (u=='x' marca bytes crudos)
//     {
//         if (u == 'x')                // bytes sueltos, sin sufijo
//             return (w);
//         frac_str[0] = u;
//         frac_str[1] = '\0';
//         res = ft_strjoin(w, frac_str);
//     }
//     else                             // < 10: un decimal
//     {
//         frac_str[0] = '.';
//         frac_str[1] = '0' + (char)frac;
//         frac_str[2] = u;
//         frac_str[3] = '\0';
//         res = ft_strjoin(w, frac_str);
//     }
//     free(w);
//     return (res);
// }

// char *ft_size_human(off_t size)
// {
//     long long s = (long long)size;
//     long long div;
//     char unit;
//     long long whole;
//     long long frac;

//     if (s < 1024LL)
//         return (ft_lltoa(s));               // bytes crudos, sin sufijo
//     if (s < 1024LL * 1024) { div = 1024LL; unit = 'K'; }
//     else if (s < 1024LL*1024*1024) { div = 1024LL*1024; unit = 'M'; }
//     else if (s < 1024LL*1024*1024*1024) { div = 1024LL*1024*1024; unit = 'G'; }
//     else { div = 1024LL*1024*1024*1024; unit = 'T'; }

//     whole = s / div;
//     if (whole >= 10)                          // ceiling al entero
//     {
//         whole = (s + div - 1) / div;
//         return (build(whole, 0, unit));
//     }
//     frac = (s % div * 10 + div - 1) / div;    // ceiling al decimo
//     if (frac >= 10) { whole++; frac = 0; }
//     if (whole >= 10)                          // el ceiling empujo a >= 10
//         return (build(whole, 0, unit));
//     return (build(whole, frac, unit));
// }
