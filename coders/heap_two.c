/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_two.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:05:36 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 11:03:12 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
Helper function used when someone leaves the line.
Reorganizes the remaining players to find the new priority.
 */
void	heapify(t_heap *h, int i)
{
	int	l;
	int	r;
	int	smallest;

	smallest = i;
	l = 2 * i + 1;
	r = 2 * i + 2;
	if (l < h->size && compare_req(h->data[l], h->data[smallest], h->is_edf))
		smallest = l;
	if (r < h->size && compare_req(h->data[r], h->data[smallest], h->is_edf))
		smallest = r;
	if (smallest != i)
	{
		swap_req(&h->data[i], &h->data[smallest]);
		heapify(h, smallest);
	}
}

/*
Gives dongle to the coder with most priority
Reorganizes the line
*/
int	heap_pop(t_heap *h, t_request *out)
{
	if (h->size <= 0)
		return (0);
	if (h->size == 1)
	{
		h->size--;
		*out = h->data[0];
		return (1);
	}
	*out = h->data[0];
	h->data[0] = h->data[h->size - 1];
	h->size--;
	heapify(h, 0);
	return (1);
}
