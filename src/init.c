/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   init.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/23 13:54:18 by vcoevert                           404   */
/*   Updated: 2026/11/27 23:44:12 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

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

static t_coder	*create_coder_structs(t_shared *shrd, t_dongle *dongles)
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
		if (pthread_cond_init(&coders[i].scheduler_cond, 0))
			break ;
	}
	if (coders && i < shrd->prms.coders)
	{
		coder_struct_destroy(coders, i);
		return (0);
	}
	return (coders);
}

static t_dongle	*create_dongle_structs(t_shared *s)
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

int	allocate_and_initialize(t_shared *shrd, t_threads *threads)
{
	int	lock_check;

	threads->dongles = create_dongle_structs(shrd);
	threads->dgl_threads = cdx_malloc(shrd->prms.coders, sizeof(pthread_t));
	threads->coders = create_coder_structs(shrd, threads->dongles);
	threads->cdr_threads = cdx_malloc(shrd->prms.coders, sizeof(pthread_t));
	lock_check = pthread_mutex_init(&shrd->shared_lock, 0);
	if (!threads->dongles || !threads->dgl_threads || !threads->coders
		|| !threads->cdr_threads || lock_check)
	{
		if (threads->dongles)
			free(threads->dongles);
		if (threads->dgl_threads)
			free(threads->dgl_threads);
		if (threads->coders)
			free(threads->coders);
		if (threads->cdr_threads)
			free(threads->cdr_threads);
		if (lock_check)
			pthread_mutex_destroy(&shrd->shared_lock);
		return (-1);
	}
	return (0);
}

int	create_threads(t_shared *shrd, t_threads *threads)
{
	int	c;
	int	d;

	c = -1;
	pthread_mutex_lock(&shrd->shared_lock);
	while (++c < shrd->prms.coders)
		if (pthread_create(&threads->dgl_threads[c], 0,
				dongle_main, &threads->dongles[c]))
			break ;
	d = -1;
	while (++d < shrd->prms.coders)
		if (pthread_create(&threads->cdr_threads[d], 0,
				coder_main, &threads->coders[d]))
			break ;
	if (c != d || d != shrd->prms.coders)
	{
		set_simulation_active(shrd, 0);
		pthread_mutex_unlock(&shrd->shared_lock);
		reap_coders(threads->cdr_threads, c);
		reap_dongles(threads, d);
		return (-1);
	}
	gettimeofday(&shrd->program_start, 0);
	pthread_mutex_unlock(&shrd->shared_lock);
	return (0);
}
