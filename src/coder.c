/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   coder.c                                                                  */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 11:20:51 by vcoevert                           404   */
/*   Updated: 2026/11/15 11:02:14 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
// TODO REMOVE

#include "codexion.h"
// from codexion import t_params, t_coder, pthread_mutex_init, 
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

int	coder_enter_state(t_coder *self, int state)
{
	int		sleep_time;
	int		ms_to_burnout;

	locked_print(self->shrd, self->id, state);
	sleep_time = self->shrd->prms.sleep_times[state];
	ms_to_burnout = self->shrd->prms.burnout - get_ms_since_timestamp(self->last_compile);
	if (ms_to_burnout < sleep_time)
		sleep_time = ms_to_burnout;
	if (sleep_time > 0)
		usleep(sleep_time * 1000);
	if (self->shrd->prms.burnout - get_ms_since_timestamp(self->last_compile) <= 0)
	{
		locked_print(self->shrd, self->id, 4);
		return (-1);
	}
	return (0);
}

int	coder_enter_compile_state(t_coder *self)
{
	int	ret;

	pthread_mutex_lock(&self->scheduler_mutex);
	pthread_mutex_lock(&self->first_dongle->state_lock);
	printf("coder %i has taken dongle %i\n", self->id, self->first_dongle->id);
	pthread_mutex_unlock(&self->first_dongle->state_lock);
	pthread_mutex_lock(&self->second_dongle->state_lock);
	printf("coder %i has taken dongle %i\n", self->id, self->second_dongle->id);
	pthread_mutex_unlock(&self->second_dongle->state_lock);
	pthread_mutex_unlock(&self->scheduler_mutex);
	gettimeofday(&self->last_compile, 0);
	ret = coder_enter_state(self, 0);
	return (ret);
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
			if (state == 0) {
				if (coder_enter_compile_state(self) == -1)
					return ((void *)0);
			}
			else if (coder_enter_state(self, state) == -1)
				return ((void *)0);
	}
	return ((void *)66);
}
