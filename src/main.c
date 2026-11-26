/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   main.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/10/22 13:25:05 by vcoevert                           404   */
/*   Updated: 2026/11/26 15:42:48 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "codexion.h"

int	main(int argc, char **argv)
{
	t_shared			shrd;
	t_threads			threads;

	if (parse_arguments(&shrd, argc, argv)
		|| allocate_and_initialize(&shrd, &threads))
		return (-1);
	if (!create_threads(&shrd, &threads))
	{
		reap_coders(threads.cdr_threads, shrd.prms.coders);
		set_simulation_active(&shrd, 0);
		reap_dongles(&threads, shrd.prms.coders);
	}
	else
		fprintf(stderr, "A thread has failed to be created");
	pthread_mutex_destroy(&shrd.shared_lock);
	coder_struct_destroy(threads.coders, shrd.prms.coders);
	dongle_struct_destroy(threads.dongles, shrd.prms.coders);
	free(threads.coders);
	free(threads.cdr_threads);
	free(threads.dongles);
	free(threads.dgl_threads);
	return (0);
}
