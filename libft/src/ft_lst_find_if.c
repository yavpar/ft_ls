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
**  ft_lst_find_if — finds the insertion position in a sorted list.
**
**  Walks the list node by node applying cmp(new, current).
**  When cmp returns TRUE it means 'new' goes BEFORE 'current',
**  that is, we found the right position.
**
**  Returns:
**      0           → new goes before the first node (insert at head)
**      1..n        → position between nodes (insert after node n-1)
**      lstsize     → new goes at the end of the list
**
**  Example:
**      list: [b] → [d] → [f]   new: [c]
**      cmp(c, b) = FALSE  → keep going
**      cmp(c, d) = TRUE   → position 1 (between b and d)
**      returns 1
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
