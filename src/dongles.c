/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   dongles.c                                                                */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/12 13:36:43 by vcoevert                           404   */
/*   Updated: 2026/11/15 00:25:15 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
// from string include strlen

#include "codexion.h"
// from codexion include t_dongle, cdx_malloc, pthread_create, 
// pthread_mutex_unlock, pthread_mutex_lock, pthread_cond_wait,
// pthread_cond_init, pthread_mutex_destroy, get_simulation_active,
// set_simulation_active
#include <unistd.h>
// from unistd include usleep

t_dongle	*create_dongle_structs(t_shared *s)
{
	t_dongle *const	dongles = cdx_malloc(s->prms.coders, sizeof(t_dongle));
	int				i;

	if (!dongles)
		return (dongles);
	i = -1;
	while (++i < s->prms.coders)
	{
		dongles[i].in_use = 0;
		dongles[i].heap[0].coder_id = -1;
		dongles[i].shrd = s;
		dongles[i].id = i;
		if (pthread_mutex_init(&dongles[i].use_lock, 0) != 0)
			break;
		if (pthread_mutex_init(&dongles[i].state_lock, 0) != 0)
		{
			pthread_mutex_destroy(&dongles[i].use_lock);
			break;
		}
		if (pthread_cond_init(&dongles[i].cooldown_activate, 0) != 0)
		{
			pthread_mutex_destroy(&dongles[i].use_lock);
			pthread_mutex_destroy(&dongles[i].state_lock);
			break;
		}
	}
	if (i < s->prms.coders)
	{
		dongle_struct_destroy(dongles, s->prms.coders);
		return (0);
	}
	return (dongles);
}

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
		write(1, "Going to sleep\n", strlen("GOING TO SLEEP1"));
		pthread_cond_wait(&self->cooldown_activate, &self->use_lock);
		if (!get_simulation_active(self->shrd))
			break;
		write(1, "Entering cooldown\n", strlen("ENTERINT COLDOWON1"));
		pthread_mutex_lock(&self->state_lock);
		self->in_use = 1;
		pthread_mutex_unlock(&self->state_lock);
		usleep(self->shrd->prms.cooldown * 1000);
		pthread_mutex_lock(&self->state_lock);
		self->in_use = 0;
		if (self->heap[0].coder_id != -1)
		{
			pthread_mutex_lock(self->heap[0].scheduler_mutex);
			pthread_cond_signal(self->heap[0].scheduler_cond);
			pthread_mutex_unlock(self->heap[0].scheduler_mutex);
		}
		pthread_mutex_unlock(&self->state_lock);
	}
	pthread_mutex_unlock(&self->use_lock);
	return (0);
}
