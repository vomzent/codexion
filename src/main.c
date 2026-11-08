/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   main.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/10/22 13:25:05 by vcoevert                           404   */
/*   Updated: 2026/11/08 13:18:51 by vcoevert            asciiart not found   */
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
// locked_print, cdx_malloc
#include <pthread.h>
// from pthread import pthread_create, pthread_join, pthread_mutex_init,
// pthread_mutex_lock, pthread_mutex_unlock, pthread_mutex_destroy

int main(int argc, char **argv)
{
	t_shared			shrd;
	t_params			prms;
	t_coder				*coders;
	pthread_t			*threads;
	int					i;
	void				*ret;

	if (parse_arguments(&prms, argc, argv))
		return (-1);
	shrd.prms = &prms;
	coders = create_coder_structs(&shrd);
	threads = cdx_malloc(prms.coders, sizeof(pthread_t));
	if (!coders || !threads || pthread_mutex_init(&shrd.printer_lock, 0))
		return (-1); //TODO HANDLE ERRORS GRACEFULLY
	i = -1;
	pthread_mutex_lock(&shrd.printer_lock);
	while (++i < prms.coders)
		if (pthread_create(&threads[i], 0, coder_main, &coders[i]))
			break;
	gettimeofday(&shrd.program_start, 0);
	pthread_mutex_unlock(&shrd.printer_lock);
	while (--i > -1)
		if (pthread_join(threads[i], (void *)&ret))
			printf("retval: %p\n", ret);
	pthread_mutex_destroy(&shrd.printer_lock);
	coder_struct_destroy(coders, prms.coders);
	free(coders);
	free(threads);
	return (0);
}
