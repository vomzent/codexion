/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   main.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/10/22 13:25:05 by vcoevert                           404   */
/*   Updated: 2026/11/19 13:24:12 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
// from stdio import printf
#include <sys/time.h>
// from time import gettimeofday
#include <unistd.h>
// from unistd import usleep
#include <stdlib.h>
// from stdlib import free
#include "codexion.h"
// from codexion.h import get_ms_since_start, t_params, create_coder_structs,
// locked_print, cdx_malloc, t_dongle coder_struct_destroy,
// dongle_struct_destroy, set_simulation_active
#include <pthread.h>
// from pthread import pthread_create, pthread_join, pthread_mutex_init,
// pthread_mutex_lock, pthread_mutex_unlock, pthread_mutex_destroy

int main(int argc, char **argv)
{
	t_shared			shrd;
	t_coder				*coders;
	pthread_t			*cdr_threads;
	t_dongle			*dongles;
	pthread_t			*dgl_threads;
	int					i;
	void				*ret;
	// struct timeval		time;

	// gettimeofday(&time, 0);
	// printf("time %li\nusec %li\n", time.tv_sec, time.tv_usec);
	// time = get_timestamp_from_ms(2500);
	// printf("time %li\nusec %li\n", time.tv_sec, time.tv_usec);
	if (parse_arguments(&shrd.prms, argc, argv))
		return (-1);
	shrd.simulation_active = 1;
	dongles = create_dongle_structs(&shrd);
	dgl_threads = cdx_malloc(shrd.prms.coders, sizeof(pthread_t));
	coders = create_coder_structs(&shrd, dongles);
	cdr_threads = cdx_malloc(shrd.prms.coders, sizeof(pthread_t));
	if (!coders || !cdr_threads || pthread_mutex_init(&shrd.shared_lock, 0) ||
		!dongles || !dgl_threads)
		return (-1); //TODO HANDLE ERRORS GRACEFULLY
	i = -1;
	pthread_mutex_lock(&shrd.shared_lock);
	while (++i < shrd.prms.coders)
		if (pthread_create(&dgl_threads[i], 0, dongle_main, &dongles[i]))
			break;
	i = -1;
	while (++i < shrd.prms.coders)
		if (pthread_create(&cdr_threads[i], 0, coder_main, &coders[i]))
			break;
		// TODO ACTUALLY HANDLE ERRORS
	gettimeofday(&shrd.program_start, 0);
	pthread_mutex_unlock(&shrd.shared_lock);
	while (--i > -1)
		if (pthread_join(cdr_threads[i], (void *)&ret))
			printf("retval: %p\n", ret);
	set_simulation_active(&shrd, 0);
	while (++i < shrd.prms.coders)
	{
		pthread_mutex_lock(&dongles[i].use_lock);
		pthread_cond_signal(&dongles[i].cooldown_activate);
		pthread_mutex_unlock(&dongles[i].use_lock);
		pthread_join(dgl_threads[i], (void *)&ret);
	}
	pthread_mutex_destroy(&shrd.shared_lock);
	coder_struct_destroy(coders, shrd.prms.coders);
	dongle_struct_destroy(dongles, shrd.prms.coders);
	free(coders);
	free(cdr_threads);
	free(dongles);
	free(dgl_threads);
	return (0);
}
