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
**  ALGORITMO (en espanol, para estudio)
**  ====================================
**
**  GNU ls -h muestra como mucho 3 caracteres significativos:
**      1.7K   4.0K   35K   184K   2.0M
**  La regla es: si la parte entera es menor que 10 se muestra UN
**  decimal; si es 10 o mas, no se muestra decimal ninguno.
**
**  --- De donde salen whole y frac ---
**
**  Partimos de 's' (bytes) y 'div' (1024 para K, 1024^2 para M...).
**
**  whole = parte entera de la division s / div
**  frac  = primer decimal de esa misma division
**
**  Ejemplo con s = 35149 bytes, div = 1024 (unidad K):
**      35149 / 1024 = 34.32...
**      whole = 34        (la parte entera)
**      frac  = 3         (el primer decimal)
**
**  --- Por que no se usa division con decimales ---
**
**  En C la division de enteros TRUNCA: 35149 / 1024 da 34, se pierde
**  el .32. Y no se pueden usar floats (la Norma 42 los prohibe aqui,
**  y ademas introducen errores de redondeo). Asi que el decimal hay
**  que sacarlo con aritmetica entera.
**
**  --- Como se saca frac: el truco del resto ---
**
**  El resto de la division guarda lo que se perdio:
**      s % div = 35149 % 1024 = 333
**  Ese 333 representa 333/1024 = 0.325... de unidad.
**
**  Para convertirlo en "primer decimal" se multiplica por 10 antes
**  de dividir:
**      333 * 10 / 1024 = 3330 / 1024 = 3
**  Multiplicar primero y dividir despues conserva la precision: si
**  dividieramos antes, 333/1024 daria 0 y se perderia todo.
**
**  --- Como se fuerza el redondeo hacia arriba (ceiling) ---
**
**  GNU redondea SIEMPRE hacia arriba, nunca trunca: 34.32K se
**  muestra como 35K, no como 34K. El truco estandar en enteros es
**  sumar (divisor - 1) antes de dividir:
**
**      ceiling(a / b)  ==  (a + b - 1) / b
**
**  Comprobacion con a = 3330, b = 1024:
**      truncado: 3330 / 1024 = 3
**      ceiling : (3330 + 1023) / 1024 = 4353 / 1024 = 4
**
**  Por eso en el codigo aparece:
**      frac = (s % div * 10 + div - 1) / div
**                              ^^^^^^^ el "+ div - 1" es el ceiling
**
**  Y para el caso sin decimal (whole >= 10) se aplica lo mismo sobre
**  la division entera completa:
**      whole = (s + div - 1) / div
**
**  --- Por que frac puede llegar a 10 ---
**
**  Si el resto es muy grande, el ceiling puede empujar frac hasta 10.
**  Ejemplo: 9.96K redondeado al decimo da frac = 10, que no es un
**  digito valido. build_str lo detecta y propaga:
**      whole += frac / 10   ->  whole pasa de 9 a 10
**      frac  =  frac % 10   ->  frac vuelve a 0
**  El resultado queda "10K" en vez del invalido "9.10K".
**
**  --- Resumen del flujo ---
**
**  1. s < 1024           -> se devuelve el numero crudo, sin sufijo
**  2. pick_unit(s)       -> elige div y la letra (K, M, G, T)
**  3. si s / div >= 10   -> whole con ceiling, frac = 0  ("35K")
**     si no              -> whole truncado, frac con ceiling ("4.0K")
**  4. build_str          -> propaga el acarreo si frac llego a 10
**  5. fill_tail          -> arma el sufijo segun whole
*/

/*
**  fill_tail — what goes after the integer part:
**      whole >= 10  ->  suffix only          ("35K")
**      whole < 10   ->  dot, decimal, suffix ("4.0K")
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
**  build_str — builds the string following the GNU ls -h rule:
**      whole >= 10  ->  "35K"   (no decimal, 3 significant digits)
**      whole < 10   ->  "4.0K"  (one decimal)
**  Receives whole and frac with the tenth's ceiling already applied;
**  here the carry is propagated if frac reached 10, and the format is
**  chosen according to whole.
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
**  pick_unit — picks divisor and suffix from the order of magnitude.
**  Returns the divisor and leaves the suffix in *unit.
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
**  ft_size_human — converts bytes to the GNU ls -h human format.
**      < 1024   ->  raw number, no suffix ("512")
**      >= 1024  ->  "4.0K", "35K", "1.2G"...
**  Returns an allocated string: the caller must free it.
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
