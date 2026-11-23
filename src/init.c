/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   init.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/23 13:54:18 by vcoevert                           404   */
/*   Updated: 2026/11/23 14:47:57 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	create_mutex_and_cond(pthread_mutex_t *mutex, pthread_cond_t *cond)
{
	if (pthread_mutex_init(mutex, 0) != 0)
		return (-1);
	if (pthread_cond_init(cond, 0) != 0)
	{
		pthread_mutex_destroy(mutex);
		return (-1);
	}
	return (0);
}

t_coder	*create_coder_structs(t_shared *shrd, t_dongle *dongles)
{
	t_coder *const	coders = cdx_malloc(shrd->prms.coders, sizeof(t_coder));
	int				i;

	i = -1;
	while (coders && ++i < shrd->prms.coders)
	{
		coders[i].shrd = shrd;
		coders[i].id = i + 1;
		coders[i].dongles[0] = &dongles[(i + (1 & i)) % shrd->prms.coders];
		coders[i].dongles[1] = &dongles[(i + !(1 & i)) % shrd->prms.coders];
		if (create_mutex_and_cond(&coders[i].scheduler_mutex,
				&coders[i].scheduler_cond))
			break ;
	}
	if (coders && i < shrd->prms.coders)
	{
		coder_struct_destroy(coders, i);
		return (0);
	}
	return (coders);
}

t_dongle	*create_dongle_structs(t_shared *s)
{
	t_dongle *const	dongles = cdx_malloc(s->prms.coders, sizeof(t_dongle));
	int				i;

	i = -1;
	while (dongles && ++i < s->prms.coders)
	{
		dongles[i].in_use = 1;
		dongles[i].heap.size = 0;
		dongles[i].shrd = s;
		dongles[i].id = i;
		if (pthread_mutex_init(&dongles[i].use_lock, 0) != 0)
			break ;
		if (create_mutex_and_cond(&dongles[i].state_lock,
				&dongles[i].cooldown_activate) == -1)
		{
			pthread_mutex_destroy(&dongles[i].use_lock);
			break ;
		}
	}
	if (dongles && i < s->prms.coders)
	{
		dongle_struct_destroy(dongles, s->prms.coders);
		return (0);
	}
	return (dongles);
}
