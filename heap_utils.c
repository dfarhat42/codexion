/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/06 14:21:33 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/06 15:39:52 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	cmp_fifo(t_request *a, t_request *b)
{
	return (a->key - b->key);
}

int	cmp_edf(t_request *a, t_request *b)
{
	if (a->key != b->key)
		return (a->key - b->key);
	return (a->seq - b->seq);
}

void	swap(t_request *a, t_request *b)
{
	t_request	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	heapify_down(t_heap *heap, int i)
{
	int	smallest;
	int	left;
	int	right;

	smallest = i;
	left = 2 * i + 1;
	right = 2 * i + 2;
	if (left < heap->size
		&& heap->cmp(&heap->data[left], &heap->data[smallest]) < 0)
		smallest = left;
	if (right < heap->size
		&& heap->cmp(&heap->data[right], &heap->data[smallest]) < 0)
		smallest = right;
	if (smallest != i)
	{
		swap(&heap->data[i], &heap->data[smallest]);
		heapify_down(heap, smallest);
	}
}
