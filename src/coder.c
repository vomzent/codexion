/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   coder.c                                                                  */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 11:20:51 by vcoevert                           404   */
/*   Updated: 2026/11/19 13:23:22 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
// TODO REMOVE

#include "codexion.h"
// from codexion import t_params, t_coder, pthread_mutex_init, t_dongle
// pthread_mutex_lock, pthread_cond_timedwait, pthread_cond_signal
#include <unistd.h>
// from unistd import usleep

t_coder	*create_coder_structs(t_shared *shrd, t_dongle *dongles)
{
	t_coder *const	coders = cdx_malloc(shrd->prms.coders, sizeof(t_coder));
	int				i;
	
	if (!coders)
		return (coders);
	i = -1;
	while (++i < shrd->prms.coders)
	{
		coders[i].shrd = shrd;
		coders[i].id = i + 1;
		coders[i].first_dongle = &dongles[(i + (1 & (i % 2))) % shrd->prms.coders];
		coders[i].second_dongle = &dongles[(i + (1 ^ (i % 2))) % shrd->prms.coders];
		if (pthread_mutex_init(&coders[i].scheduler_mutex, 0) != 0)
			break;
		if (pthread_cond_init(&coders[i].scheduler_cond, 0) != 0)
		{
			pthread_mutex_destroy(&coders[i].scheduler_mutex);
			break;
		}
	}
	if (i < shrd->prms.coders)
	{
		coder_struct_destroy(coders, i);
		return (0);
	}
	return (coders);
}

int	coder_struct_destroy(t_coder *coders, int amount)
{
	int	i;

	i = -1;
	while(++i < amount)
	{
		pthread_mutex_destroy(&coders[i].scheduler_mutex);
		pthread_cond_destroy(&coders[i].scheduler_cond);
	}
	return (0);
}

int	coder_ms_to_burnout(t_coder *self)
{
	return (self->shrd->prms.burnout -
			get_ms_since_timestamp(self->last_compile));
}

int	coder_enter_state(t_coder *self, int state)
{
	int		sleep_time;
	int		ms_to_burnout;

	ms_to_burnout = coder_ms_to_burnout(self);
	if (ms_to_burnout)
		locked_print(self->shrd, self->id, state);
	sleep_time = self->shrd->prms.sleep_times[state];
	if (ms_to_burnout < sleep_time)
		sleep_time = ms_to_burnout;
	if (sleep_time > 0)
		usleep(sleep_time * 1000);
	if (coder_ms_to_burnout(self) <= 0)
	{
		locked_print(self->shrd, self->id, 4);
		return (-1);
	}
	return (0);
}

int	coder_try_locking_dongle(t_coder *self, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->state_lock);
	if (!dongle->in_use) //|| prioriy_is_first(dongle, coder))
	{
		dongle->in_use = 1;
		pthread_mutex_lock(&dongle->use_lock);
		// remove self from dongle queue
		locked_print(self->shrd, self->id, 3);
		pthread_mutex_unlock(&dongle->state_lock);
		return (1);
	}
	//put self in priority queue if not inside already
	pthread_mutex_unlock(&dongle->state_lock);
	return (0);
}

void	coder_unlock_dongle(t_dongle *dongle)
{
	// pthread_mutex_lock(&dongle->state_lock);
	pthread_cond_signal(&dongle->cooldown_activate);
	// pthread_mutex_unlock(&dongle->state_lock);
	pthread_mutex_unlock(&dongle->use_lock);
}

int	coder_enter_compile_state(t_coder *self)
{
	int				checks;
	struct timespec	burnouttime;

	checks = 0;
	pthread_mutex_lock(&self->scheduler_mutex);
	while (coder_ms_to_burnout(self) > 0)
	{
		if (!(checks & 1))
			checks += coder_try_locking_dongle(self, self->first_dongle);
		if ((checks & 1) && !(checks & 2))
			checks += coder_try_locking_dongle(self, self->second_dongle) << 1;
		if ((checks & 3) == 3 && coder_ms_to_burnout(self) > 0)
		{
			gettimeofday(&self->last_compile, 0);
			checks += (!coder_enter_state(self, 0)) << 2;
			break;
		}
		else
		{
			burnouttime = get_timespec_from_ms(coder_ms_to_burnout(self));
			pthread_cond_timedwait(&self->scheduler_cond, &self->scheduler_mutex,
					&burnouttime);
		}
	}
	pthread_mutex_unlock(&self->scheduler_mutex);
	if (!(checks & 4))
		locked_print(self->shrd, self->id, 4);
	// printf("\n\n%i %i\n", self->id, checks);
	if (checks & 1)
		coder_unlock_dongle(self->first_dongle);
	if (checks & 2)
		coder_unlock_dongle(self->second_dongle);
	return (checks & 4);
}

void	*coder_main(void *arg)
{
	t_coder *const	self = arg;
	int				i;
	int				state;

	pthread_mutex_lock(&self->shrd->shared_lock);
	self->last_compile = self->shrd->program_start;
	pthread_mutex_unlock(&self->shrd->shared_lock);
	i = -1;
	while (++i < self->shrd->prms.win_condition &&
			get_simulation_active(self->shrd))
	{
		state = -1;
		while (++state < 3)
			if (state == 0)
			{
				if (coder_enter_compile_state(self) == -1)
					return ((void *)0);
			}
			else if (coder_enter_state(self, state) == -1)
				return ((void *)0);
	}
	return ((void *)66);
}
