/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lst_insert.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:20:37 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:20:37 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
**  ft_lst_insert — inserta un nodo en una posicion especifica de la lista
**
**  pos == 0        → insertar antes del primer nodo (nuevo head)
**  pos == 1..n-1   → insertar entre el nodo (pos-1) y el nodo (pos)
**  pos >= lstsize  → insertar al final de la lista
**
**  Las dos operaciones clave en orden obligatorio:
**      1. new->next  = current   (asegurar enlace hacia adelante PRIMERO)
**      2. prev->next = new       (romper enlace viejo DESPUES)
**  Invertir el orden provoca perder la referencia al resto de la lista.
**
**  Ejemplo:
**      lista: [A] → [C]   new: [B]   pos: 1
**      resultado: [A] → [B] → [C]
	t_list  *prev;       nodo anterior al punto de insercion 
	t_list  *current;    nodo en la posicion 'pos' (el que quedara 
							despues de new)
	int     i;           contador para llegar a la posicion

	if (!lst || !new)    guardas: nada que hacer si son NULL
		return ;
	if (!*lst || pos <= 0)   lista vacia o posicion 0: insertar al inicio 
	{
		new->next = *lst;    new apunta al antiguo head (o NULL 
								si lista vacia)
		*lst = new;          new se convierte en el nuevo head
		return ;
	}
	prev = *lst;         empezamos prev en el primer nodo 
	current = prev->next;    current empieza en el segundo nodo
	i = 1;               ya estamos en posicion 1
	while (current && i < pos)   avanzamos hasta llegar a la 
								posicion buscada
	{
		prev = current;          prev avanza un nodo
		current = current->next;/current avanza un nodo
		i++;                     incrementamos el contador de posicion 
	}
	 aqui: prev = nodo[pos-1], current = nodo[pos] o NULL si es el final
	new->next  = current;    1. new apunta hacia adelante (nunca perder
								 current)
	prev->next = new;        2. rompemos el link viejo y conectamos new
*/
void	ft_lst_insert(t_list **lst, t_list *new, int pos)
{
	t_list	*prev;
	t_list	*current;
	int		i;

	if (!lst || !new)
		return ;
	if (!*lst || pos <= 0)
	{
		new->next = *lst;
		*lst = new;
		return ;
	}
	prev = *lst;
	current = prev->next;
	i = 1;
	while (current && i < pos)
	{
		prev = current;
		current = current->next;
		i++;
	}
	new->next = current;
	prev->next = new;
}
