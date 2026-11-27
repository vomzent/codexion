/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   dongles.c                                                                */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/12 13:36:43 by vcoevert                           404   */
/*   Updated: 2026/11/27 22:47:48 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

int	dongle_struct_destroy(t_dongle *dongles, int amount)
{
	int	i;

	i = -1;
	while (++i < amount)
	{
		pthread_mutex_destroy(&dongles[i].use_lock);
		pthread_mutex_destroy(&dongles[i].state_lock);
		pthread_cond_destroy(&dongles[i].cooldown_activate);
	}
	return (0);
}

void	reap_dongles(t_threads *threads, int amount)
{
	while (--amount > -1)
	{
		pthread_mutex_lock(&threads->dongles[amount].state_lock);
		pthread_cond_signal(&threads->dongles[amount].cooldown_activate);
		pthread_mutex_unlock(&threads->dongles[amount].state_lock);
		pthread_join(threads->dgl_threads[amount], (void *)0);
	}
}

void	*dongle_main(void *arg)
{
	t_dongle *const	self = arg;

	pthread_mutex_lock(&self->state_lock);
	self->in_use = 0;
	while (get_simulation_active(self->shrd))
	{
		pthread_cond_wait(&self->cooldown_activate, &self->state_lock);
		if (!get_simulation_active(self->shrd))
			break ;
		self->in_use = 1;
		pthread_mutex_lock(&self->use_lock);
		pthread_mutex_unlock(&self->state_lock);
		usleep(self->shrd->prms.cooldown * 1000);
		pthread_mutex_unlock(&self->use_lock);
		pthread_mutex_lock(&self->state_lock);
		self->in_use = 0;
		if (self->heap.size)
		{
			// pthread_mutex_lock(self->heap.array[0].scheduler_mutex);
			pthread_cond_signal(self->heap.array[0].scheduler_cond);
			// pthread_mutex_unlock(self->heap.array[0].scheduler_mutex);
		}
	}
	pthread_mutex_unlock(&self->state_lock);
	return (0);
}
