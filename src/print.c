/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   print.c                                                                  */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 14:11:05 by vcoevert                           404   */
/*   Updated: 2026/11/05 16:33:01 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
// from codexion include t_shared, get_ms_since_timestamp, cdx_itoa
#include <pthread.h>
// from pthread include pthread_mutex_lock
#include <unistd.h>
//from unistd import write
#include <string.h>
// from string import strlen
#include <stdlib.h>
// from stdlib import free
// #include <stdio.h>
// from stdio include printf

// LOCKED PRINT DOESNT SUPPORT STRINGS LARGER THAN INT MAX!!! DONT DO IT!!!
int locked_print(t_shared *shrd, int coder_id, char *action)
{
	char	*ms;
	char	*id;
	int		ret;

	ret = 0;
	if (pthread_mutex_lock(&shrd->printer_lock) == 0)
	{
		ms = cdx_itoa(get_ms_since_timestamp(shrd->program_start));
		id = cdx_itoa(coder_id);
		if (ms  && id && action)
		{
			ret += write(1, ms, strlen(ms));
			ret += write(1, " ", 1);
			ret += write(1, id, strlen(id));
			ret += write(1, " ", 1);
			ret += write(1, action, strlen(action));
			ret += write(1, "\n", 1);
			if ((size_t)ret != strlen(ms) + strlen(id) + strlen(action) + 3)
				ret = -1;
		}
		free(ms);
		free(id);
		pthread_mutex_unlock(&shrd->printer_lock);
		return (ret);
	}
	return (-1);
}
