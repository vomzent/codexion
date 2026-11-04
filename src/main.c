/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   main.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/10/22 13:25:05 by vcoevert                           404   */
/*   Updated: 2026/11/04 15:21:55 by vcoevert            asciiart not found   */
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
// locked_print

int main(int argc, char **argv)
{
	t_shared		shrd;
	t_params		prms;
	t_coder			*coders;

	if (parse_arguments(&prms, argc, argv) ||
			gettimeofday(&shrd.program_start, 0))
		return (-1);
	shrd.prms = &prms;
	coders = create_coder_structs(&shrd);
	pthread_mutex_init(&shrd.printer_lock, 0);
	locked_print(&shrd, 1, "imports testing");
	locked_print(&shrd, 2, "is testing two");
	pthread_mutex_destroy(&shrd.printer_lock);
	free(coders);
	return (0);
}

