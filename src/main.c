/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   main.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/10/22 13:25:05 by vcoevert                           404   */
/*   Updated: 2026/11/04 13:48:00 by vcoevert            asciiart not found   */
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
// from codexion.h import get_ms_since_start, t_params, 

int main(int argc, char **argv)
{
	t_params		prms;
	t_coder			*coders;

	if (parse_arguments(&prms, argc, argv) ||
			gettimeofday(&prms.program_start, 0))
		return (-1);
	coders = create_coder_structs(&prms);
	free(coders);
	return (0);
}

