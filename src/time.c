/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   time.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/01 16:36:02 by vcoevert                           404   */
/*   Updated: 2026/11/04 14:47:47 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// implementation does not handle int overflow
// implementation not ready for Y2K38
int	get_ms_since_timestamp(struct timeval start)
{
	struct timeval now;
	int microsec;
	int	ret;

	microsec = 0;
	if (gettimeofday(&now, 0))
		return (-1);
	if (now.tv_usec < start.tv_usec)
	{
		now.tv_sec -= 1;
		microsec = 1000000;
	}
	ret = (now.tv_sec - start.tv_sec) * 1000;
	ret += (microsec + now.tv_usec - start.tv_usec) / 1000;
	return (ret);
}
