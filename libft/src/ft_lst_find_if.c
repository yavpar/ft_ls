/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lst_find_if.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:20:32 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:20:32 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
**  ft_lst_find_if — busca la posicion de insercion en una lista ordenada
**
**  Recorre la lista nodo por nodo aplicando cmp(new, current).
**  Cuando cmp retorna TRUE significa que 'new' va ANTES que 'current',
**  es decir, encontramos la posicion correcta.
**
**  Retorna:
**      0           → new va antes del primer nodo (insertar al inicio)
**      1..n        → posicion entre nodos (insertar despues del nodo n-1)
**      lstsize     → new va al final de la lista
**
**  Ejemplo:
**      lista: [b] → [d] → [f]   new: [c]
**      cmp(c, b) = FALSE  → seguir
**      cmp(c, d) = TRUE   → posicion 1 (entre b y d)
**      retorna 1

	t_list  *current;    nodo actual recorrido en cada iteracion
	int     pos;         posicion actual en la lista, empieza en 0

	if (!lst || !*lst)   lista vacia: la posicion es siempre 0
		return (0);
	current = *lst;      empezamos desde el primer nodo (head)
	pos = 0;             posicion inicial: antes del primer nodo
	while (current)      recorremos hasta llegar al final (NULL)
	{
		 aplicamos la funcion de comparacion entre new y el nodo actual
		 si cmp retorna TRUE: 
				new pertenece ANTES que current → posicion encontrada
		if (cmp(new->content, current->content))
			return (pos);    retornamos la posicion donde insertar
		current = current->next;     avanzamos al siguiente nodo
		pos++;                       incrementamos la posicion
	}
	return (pos);    new va al final: retornamos el tamaño de la lista 
*/
int	ft_lst_find_if(t_list **lst, t_list *new, int (*cmp)(void *, void *))
{
	t_list	*current;
	int		pos;

	if (!lst || !*lst)
		return (0);
	current = *lst;
	pos = 0;
	while (current)
	{
		if (cmp(new->content, current->content))
			return (pos);
		current = current->next;
		pos++;
	}
	return (pos);
}
