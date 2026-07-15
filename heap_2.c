/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/06 15:45:41 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/07 14:18:35 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

t_request	heap_peek(t_heap *heap)
{
	return (heap->data[0]);
}

int	heap_is_empty(t_heap *heap)
{
	if (heap->size == 0)
		return (1);
	return (0);
}

void	heap_destroy(t_heap *heap)
{
	free(heap->data);
	heap->data = NULL;
	heap->size = 0;
	heap->capacity = 0;
}
