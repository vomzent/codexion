/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   main.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/01 16:57:42 by vcoevert                           404   */
/*   Updated: 2026/11/01 17:43:29 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
#include "time.c"

int main(void)
{
	struct timeval start;
	struct timeval time;
	struct timeval newtime;

	gettimeofday(&start, 0);
	gettimeofday(&time, 0);
	gettimeofday(&newtime, 0);
	usleep(1000000);
	while (newtime.tv_usec >= time.tv_usec)
	{
		time.tv_sec = newtime.tv_sec;
		time.tv_usec = newtime.tv_usec;
		gettimeofday(&newtime, 0);
	}
	printf("%lu startsec %lu startusec\n", start.tv_sec, start.tv_usec);
	printf("%lu oldsec %lu oldusec\n", time.tv_sec, time.tv_usec);
	printf("%lu newsec %lu newusec\n", newtime.tv_sec, newtime.tv_usec);
	printf("%i runtime", get_ms_since_start(start));
	return (0);
}
