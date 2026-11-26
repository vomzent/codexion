/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   shared.c                                                                 */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 14:11:05 by vcoevert                           404   */
/*   Updated: 2026/11/26 15:48:47 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int	get_simulation_active(t_shared *shrd)
{
	int	ret;

	pthread_mutex_lock(&shrd->shared_lock);
	ret = shrd->simulation_active;
	pthread_mutex_unlock(&shrd->shared_lock);
	return (ret);
}

void	set_simulation_active(t_shared *shrd, int value)
{
	pthread_mutex_lock(&shrd->shared_lock);
	shrd->simulation_active = value;
	pthread_mutex_unlock(&shrd->shared_lock);
}

static char	*locked_print_get_message(char state)
{
	char	*message;

	if (state == 0)
		message = "is compiling";
	else if (state == 1)
		message = "is debugging";
	else if (state == 2)
		message = "is refactoring";
	else if (state == 3)
		message = "has taken a dongle";
	else
		message = "burned out";
	return (message);
}

static int	locked_print_print_message(char *ms, char *id, char *message)
{
	int	ret;

	ret = 0;
	ret += write(1, ms, strlen(ms));
	ret += write(1, " ", 1);
	ret += write(1, id, strlen(id));
	ret += write(1, " ", 1);
	ret += write(1, message, strlen(message));
	ret += write(1, "\n", 1);
	if ((size_t)ret != strlen(ms) + strlen(id) + strlen(message) + 3)
		ret = -1;
	return (ret);
}

int	locked_print(t_shared *shrd, int coder_id, char state)
{
	char		*ms;
	char *const	id = cdx_itoa(coder_id);
	char *const	message = locked_print_get_message(state);
	int			ret;

	ret = -1;
	pthread_mutex_lock(&shrd->shared_lock);
	ms = cdx_itoa(get_ms_since_timestamp(shrd->program_start));
	if (ms && id && shrd->simulation_active)
		ret = locked_print_print_message(ms, id, message);
	free(ms);
	free(id);
	if (state == 4)
		shrd->simulation_active = 0;
	pthread_mutex_unlock(&shrd->shared_lock);
	return (ret);
}
