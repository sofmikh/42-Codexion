/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:05:36 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 11:02:08 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Creates the waiting line (Heap) for a dongle
 */
int	heap_init(t_heap *h, int capacity, int is_edf)
{
	h->data = malloc(sizeof(t_request) * capacity);
	if (!h->data)
		return (0);
	h->size = 0;
	h->capacity = capacity;
	h->is_edf = is_edf;
	return (1);
}

/*
 * Destroys the waiting line when the game is over
 */
void	heap_free(t_heap *h)
{
	if (h->data)
		free(h->data);
}

/*
Compares two players waiting in line to see who should go first
*/
int	compare_req(t_request a, t_request b, int is_edf)
{
	if (is_edf)
	{
		if (a.deadline != b.deadline)
			return (a.deadline < b.deadline);
		return (a.req_time < b.req_time);
	}
	return (a.req_time < b.req_time);
}

/*
Helper function to swap two players' positions in the line
*/
void	swap_req(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

/*
When a coder is added, it goes to the back
and goes up in line until its priority is reached
*/
int	heap_push(t_heap *h, t_request req)
{
	int	i;
	int	parent;

	if (h->size >= h->capacity)
		return (0);
	i = h->size++;
	h->data[i] = req;
	while (i != 0)
	{
		parent = (i - 1) / 2;
		if (compare_req(h->data[i], h->data[parent], h->is_edf))
		{
			swap_req(&h->data[i], &h->data[parent]);
			i = parent;
		}
		else
			break ;
	}
	return (1);
}
