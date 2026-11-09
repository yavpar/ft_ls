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
**  ft_lst_insert — inserts a node at a given position in the list.
**
**  pos == 0        → insert before the first node (new head)
**  pos == 1..n-1   → insert between node (pos-1) and node (pos)
**  pos >= lstsize  → insert at the end of the list
**
**  The two key operations, in mandatory order:
**      1. new->next  = current   (secure the forward link FIRST)
**      2. prev->next = new       (break the old link AFTERWARDS)
**  Reversing the order loses the reference to the rest of the list.
**
**  Example:
**      list: [A] → [C]   new: [B]   pos: 1
**      result: [A] → [B] → [C]
*/

/*
**  Algoritmo paso a paso:
**
**  1. Guardas: si lst o new son NULL, no hay nada que hacer.
**  2. Caso especial — lista vacia o pos <= 0:
**        new apunta al antiguo head (o NULL si la lista estaba vacia)
**        new pasa a ser el nuevo head
**        terminar aqui
**  3. Caso general — arrancar prev en el primer nodo y current en el
**     segundo; el contador empieza en 1 porque ya estamos en pos 1.
**  4. Avanzar prev y current a la vez mientras current exista y el
**     contador no llegue a pos.
**  5. Al salir del bucle: prev = nodo[pos-1], current = nodo[pos]
**     (o NULL si llegamos al final de la lista).
**  6. Enlazar: primero new hacia current, despues prev hacia new.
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
