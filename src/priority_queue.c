/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   priority_queue.c                                                         */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/21 15:23:56 by vcoevert                           404   */
/*   Updated: 2026/11/23 13:24:28 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
// TODO REMOVE

#include "codexion.h"
//from codexion import t_coder, t_heap, t_queue_ticket, coder_ms_to_burnout

void	add_to_queue(t_coder *self, t_dongle *dongle)
{
	int				i;
	t_queue_ticket	ticket;

	i = dongle->heap.size;
	ticket.coder_id = self->id;
	ticket.priority_val = get_ms_since_timestamp(self->shrd->program_start);
	if (self->shrd->prms.scheduler == 1)
		ticket.priority_val += coder_ms_to_burnout(self);
	ticket.scheduler_mutex = &self->scheduler_mutex;
	ticket.scheduler_cond = &self->scheduler_cond;
	dongle->heap.array[i] = ticket;
	while (i > 0 && dongle->heap.array[(i - 1) / 2].priority_val
		> dongle->heap.array[i].priority_val)
	{
		dongle->heap.array[i] = dongle->heap.array[(i - 1) / 2];
		i = (i - 1) / 2;
		dongle->heap.array[i] = ticket;
	}
	dongle->heap.size++;
}

static void	heapify_from_index(t_heap *heap, int index)
{
	int				child;
	t_queue_ticket	tmp;

	while (1)
	{
		child = 2 * index + 1;
		if (child + 1 < heap->size && heap->array[child + 1].priority_val
			< heap->array[child].priority_val)
			child += 1;
		if (child < heap->size && heap->array[child].priority_val
			< heap->array[index].priority_val)
		{
			tmp = heap->array[index];
			heap->array[index] = heap->array[child];
			heap->array[child] = tmp;
			index = child;
		}
		else
			break ;
	}
}

void	remove_from_queue(t_dongle *dongle)
{
	if (!dongle->heap.size)
		return ;
	dongle->heap.array[0] = dongle->heap.array[dongle->heap.size - 1];
	dongle->heap.size--;
	heapify_from_index(&dongle->heap, 0);
}

int	first_in_queue(t_dongle *dongle, t_coder *coder)
{
	if (!dongle->heap.size)
		return (1);
	if (dongle->heap.array[0].coder_id == coder->id)
		return (1);
	return (0);
}

int	coder_in_queue(t_coder *coder, t_dongle *dongle)
{
	int	i;

	i = -1;
	while (++i < dongle->heap.size)
		if (dongle->heap.array[i].coder_id == coder->id)
			return (1);
	return (0);
}
