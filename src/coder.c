/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   coder.c                                                                  */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 11:20:51 by vcoevert                           404   */
/*   Updated: 2026/11/27 23:35:55 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

static int	coder_enter_state(t_coder *self, int state)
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

static int	coder_try_locking_dongle(t_coder *self, t_dongle *dongle)
{
	struct timespec	burnouttime;

	pthread_mutex_lock(&dongle->state_lock);
	while (coder_ms_to_burnout(self) > 0)
	{
		if (!dongle->in_use && first_in_queue(dongle, self))
		{
			dongle->in_use = 1;
			pthread_mutex_lock(&dongle->use_lock);
			remove_from_queue(dongle);
			locked_print(self->shrd, self->id, 3);
			pthread_mutex_unlock(&dongle->state_lock);
			return (1);
		}
		if (!coder_in_queue(self, dongle))
			add_to_queue(self, dongle);
		burnouttime = get_timespec_from_ms(coder_ms_to_burnout(self));
		pthread_cond_timedwait(&self->scheduler_cond,
			&dongle->state_lock, &burnouttime);
	}
		pthread_mutex_unlock(&dongle->state_lock);
	return (0);
}

static int	coder_enter_compile_state(t_coder *self)
{
	int				checks;
	// struct timespec	burnouttime;

	checks = 0;
	// while (coder_ms_to_burnout(self) > 0)
	// {
	if (coder_ms_to_burnout(self) > 0)
		checks += coder_try_locking_dongle(self, self->dongles[0]);
	if (coder_ms_to_burnout(self) > 0)
		checks += coder_try_locking_dongle(self, self->dongles[1]) << 1;
	if (coder_ms_to_burnout(self) > 0)
		{
			gettimeofday(&self->last_compile, 0);
			checks += (!coder_enter_state(self, 0)) << 2;
			return (checks);
		}
	// else if (coder_ms_to_burnout(self) > 0)
	// {
	// 	burnouttime = get_timespec_from_ms(coder_ms_to_burnout(self));
	// 	pthread_cond_timedwait(&self->scheduler_cond,
	// 		&self->scheduler_mutex, &burnouttime);
	// }
	// }
	return (checks);
}

static int	coder_try_compiling(t_coder *self)
{
	int				checks;

	if (self->dongles[0] == self->dongles[1])
		usleep(coder_ms_to_burnout(self) * 1000);
	checks = coder_enter_compile_state(self);
	if (!(checks & 4))
		locked_print(self->shrd, self->id, 4);
	if (checks & 1)
		coder_unlock_dongle(self->dongles[0]);
	if (checks & 2)
		coder_unlock_dongle(self->dongles[1]);
	return !(checks & 4);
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
	while (++i < self->shrd->prms.win_condition
		&& get_simulation_active(self->shrd))
	{
		state = -1;
		while (++state < 3)
		{
			if (state == 0)
			{
				if (coder_try_compiling(self))
					return ((void *)0);
			}
			else if (coder_enter_state(self, state) == -1)
				return ((void *)0);
		}
	}
	return ((void *)66);
}
