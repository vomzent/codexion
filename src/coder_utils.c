/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   coder_utils.c                                                            */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/25 19:46:55 by vcoevert                           404   */
/*   Updated: 2026/11/26 14:48:30 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	coder_struct_destroy(t_coder *coders, int amount)
{
	int	i;

	i = -1;
	while (++i < amount)
	{
		pthread_mutex_destroy(&coders[i].scheduler_mutex);
		pthread_cond_destroy(&coders[i].scheduler_cond);
	}
	return (0);
}

int	coder_ms_to_burnout(t_coder *self)
{
	return (self->shrd->prms.burnout
		- get_ms_since_timestamp(self->last_compile));
}

void	coder_unlock_dongle(t_dongle *dongle)
{
	pthread_cond_signal(&dongle->cooldown_activate);
	pthread_mutex_unlock(&dongle->use_lock);
}

void	reap_coders(pthread_t *cdr_threads, int amount)
{
	while (--amount > -1)
		pthread_join(cdr_threads[amount], (void *)0);
}
