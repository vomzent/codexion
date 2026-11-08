/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   coder.c                                                                  */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 11:20:51 by vcoevert                           404   */
/*   Updated: 2026/11/08 13:18:07 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
// from codexion import t_params, t_coder, pthread_mutex_init, 
#include <unistd.h>
// from unistd import usleep

t_coder	*create_coder_structs(t_shared *shrd)
{
	t_coder *const	coders = cdx_malloc(shrd->prms->coders, sizeof(t_coder));
	int				i;
	
	if (!coders)
		return (coders);
	i = -1;
	while (++i < shrd->prms->coders)
	{
		coders[i].shrd = shrd;
		coders[i].id = i + 1;
		coders[i].left_dongle = 0;
		coders[i].right_dongle = 0;
		if (pthread_mutex_init(&coders[i].scheduler_mutex, 0) != 0)
			break;
		if (pthread_cond_init(&coders[i].scheduler_cond, 0) != 0)
			break;
	}
	// TODO: free coders if something goes wrong
	// if (i < prms->coders)
	// {
	// 	pthread_mutex_destroy($coders[i].scheduler_mutex);
	// 	pthread_cond_destroy($coders[i].scheduler_cond);
	// 	i--;
	// 	ret = -1;
	// }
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
	char	*message;
	int		sleep_time;
	int		ms_to_burnout;

	if (state == 0)
		message = "is compiling";
	else if (state == 1)
		message = "is debugging";
	else
		message = "is refactoring";
	locked_print(self->shrd, self->id, message);
	sleep_time = self->shrd->prms->sleep_times[state];
	ms_to_burnout = self->shrd->prms->burnout - get_ms_since_timestamp(self->last_compile);
	if (ms_to_burnout < sleep_time)
		sleep_time = ms_to_burnout;
	if (sleep_time > 0)
		usleep(sleep_time * 1000);
	if (self->shrd->prms->burnout - get_ms_since_timestamp(self->last_compile) < 0)
	{
		locked_print(self->shrd, self->id, "burned out");
		return (-1);
	}
	return (0);
}

void	*coder_main(void *arg)
{
	t_coder *const	self = arg;
	int				i;
	int				state;

	pthread_mutex_lock(&self->shrd->printer_lock);
	pthread_mutex_unlock(&self->shrd->printer_lock);
	i = -1;
	while (++i < self->shrd->prms->win_condition)
	{
		state = -1;
		while (++state < 3)
			if (coder_enter_state(self, state) == -1)
				return (pthread_mutex_unlock(&self->scheduler_mutex), (void *)0);
	}
	return ((void *)66);
}
