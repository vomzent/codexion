/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   dongles.c                                                                */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/12 13:36:43 by vcoevert                           404   */
/*   Updated: 2026/11/23 13:56:29 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
//TODO REMOVE

#include <string.h>
// from string include strlen

#include "codexion.h"
// from codexion include t_dongle, cdx_malloc, pthread_create, 
// pthread_mutex_unlock, pthread_mutex_lock, pthread_cond_wait,
// pthread_cond_init, pthread_mutex_destroy, get_simulation_active,
// set_simulation_active
#include <unistd.h>
// from unistd include usleep

int	dongle_struct_destroy(t_dongle *dongles, int amount)
{
	int	i;

	i = -1;
	while(++i < amount)
	{
		pthread_mutex_destroy(&dongles[i].use_lock);
		pthread_mutex_destroy(&dongles[i].state_lock);
		pthread_cond_destroy(&dongles[i].cooldown_activate);
	}
	return (0);
}

void *dongle_main(void *arg)
{
	t_dongle *const self = arg;

	pthread_mutex_lock(&self->use_lock);
	pthread_mutex_lock(&self->state_lock);
	self->in_use = 0;
	pthread_mutex_unlock(&self->state_lock);
	while(get_simulation_active(self->shrd))
	{
		pthread_cond_wait(&self->cooldown_activate, &self->use_lock);
		if (!get_simulation_active(self->shrd))
			break;
		pthread_mutex_lock(&self->state_lock);
		self->in_use = 1;
		pthread_mutex_unlock(&self->state_lock);
		usleep(self->shrd->prms.cooldown * 1000);
		pthread_mutex_lock(&self->state_lock);
		self->in_use = 0;
		if (self->heap.size)
		{
			// int i = -1;
			// while (++i < self->heap.size)
			// 	printf("queue %i %i\n", self->heap.array[i].priority_val, self->heap.array[i].coder_id);
			pthread_mutex_lock(self->heap.array[0].scheduler_mutex);
			pthread_cond_signal(self->heap.array[0].scheduler_cond);
			pthread_mutex_unlock(self->heap.array[0].scheduler_mutex);
		}
		pthread_mutex_unlock(&self->state_lock);
	}
	pthread_mutex_unlock(&self->use_lock);
	return (0);
}
