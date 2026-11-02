/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   main.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/01 16:57:42 by vcoevert                           404   */
/*   Updated: 2026/11/02 12:58:04 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
// from stdio import printf
#include <sys/time.h>
// from time import gettimeofday
#include <unistd.h>
// from unistd import usleep
#include "codexion.h"
// from codexion.h import get_ms_since_start, t_codex

int main(int argc, char **argv)
{
	struct timeval	start;
	struct timeval	time;
	struct timeval	newtime;
	t_codex			cdx;

	gettimeofday(&start, 0);
	if (parse_arguments(&cdx, argc, argv))
		return (-1);
	// for (int i = 0; i < 8; i++)
	// 	printf("Parameter %i\n", *(&cdx.coders + i * sizeof(int)));
	printf("%i\n", cdx.coders);
	printf("%i\n", cdx.burnout);
	printf("%i\n", cdx.compile);
	printf("%i\n", cdx.debug);
	printf("%i\n", cdx.refactor);
	printf("%i\n", cdx.win_condition);
	printf("%i\n", cdx.scheduler);
	gettimeofday(&time, 0);
	gettimeofday(&newtime, 0);
	usleep(cdx.cooldown);
	// while (newtime.tv_usec >= time.tv_usec)
	// {
	// 	time.tv_sec = newtime.tv_sec;
	// 	time.tv_usec = newtime.tv_usec;
	// 	gettimeofday(&newtime, 0);
	// }
	printf("%lu startsec %lu startusec\n", start.tv_sec, start.tv_usec);
	// printf("%lu oldsec %lu oldusec\n", time.tv_sec, time.tv_usec);
	printf("%lu newsec %lu newusec\n", newtime.tv_sec, newtime.tv_usec);
	printf("%i runtime", get_ms_since_start(start));
	return (0);
}
