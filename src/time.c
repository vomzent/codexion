/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   time.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/01 16:36:02 by vcoevert                           404   */
/*   Updated: 2026/11/19 13:25:04 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
// from codexion import struct timeval, gettimeofday, cdx_memset

// implementation not ready for Y2K38
int	get_ms_since_timestamp(struct timeval start)
{
	struct timeval	now;
	int				microsec;
	int				ret;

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

struct timespec	get_timespec_from_ms(int ms)
{
	struct timeval	now;
	struct timespec	ret;

	cdx_memset(&now, 0, sizeof(struct timeval));
	gettimeofday(&now, 0);
	ret.tv_sec = ms / 1000 + now.tv_sec;
	ret.tv_nsec = ((ms % 1000) * 1000) + now.tv_usec;
	ret.tv_sec += ret.tv_nsec / 1000000;
	ret.tv_nsec = (ret.tv_nsec % 1000000) * 1000;
	return (ret);
}
