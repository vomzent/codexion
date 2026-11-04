/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   print.c                                                                  */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 14:11:05 by vcoevert                           404   */
/*   Updated: 2026/11/04 15:28:09 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
// from codexion include t_shared, get_ms_since_timestamp
#include <pthread.h>
// from pthread include pthread_mutex_lock
#include <stdio.h>
// from stdio include printf

int locked_print(t_shared *shrd, int coder_id, char *action)
{	
	int	ret;

	ret = -1;
	if (pthread_mutex_lock(&shrd->printer_lock) == 0)
		ret = printf("%i %i %s\n", get_ms_since_timestamp(shrd->program_start),
				coder_id, action);
	pthread_mutex_unlock(&shrd->printer_lock);
	return (ret);
}
