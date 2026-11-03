/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   main.c                                                                   */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/10/22 13:25:05 by vcoevert                           404   */
/*   Updated: 2026/11/03 14:36:18 by vcoevert            asciiart not found   */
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

// #include <pthread.h>
// #include <stdio.h>
// #include <sys/time.h>
// #include <string.h>
// #include <unistd.h>
//
// void	*coder(void *arg)
// {
// 	char	*s;
//
// 	s = (char *)arg;
// 	write(1, "I'm a coder; ", strlen("I'm a coder; "));
// 	write(1, s, strlen(s));
// 	write(1, "\n", 1);
// 	return 0;
// }
//
// int	main(void)
// {
// 	pthread_t		threads[2];
// 	struct timeval	starttime;
// 	struct timeval	nowtime;
// 	int				thread_check[2];
// 	int				i;
//
// 	if (gettimeofday(&starttime, 0))
// 		return (fprintf(stderr, "time failed to acquire"), 1);
// 	i = 0;
// 	printf("start %ld sec\n", starttime.tv_sec);
// 	printf("start %ld msec\n", starttime.tv_usec);
// 	thread_check[0] = pthread_create(&threads[0], 0, coder, "Wow such code");
// 	thread_check[1] = pthread_create(&threads[1], 0, coder, "wow such coding");
//
// 	while (i < 2)
// 	{
// 		if (!thread_check[i])
// 			pthread_join(threads[i], NULL);
// 		i++;
// 	}
// 	if (gettimeofday(&nowtime, 0))
// 		return (fprintf(stderr, "getting time failed"), 1);
// 	printf("end %ld sec\n", nowtime.tv_sec);
// 	printf("end %ld msec\n", nowtime.tv_usec);
// 	printf("program took %ld microseconds", nowtime.tv_usec - starttime.tv_usec);
// 	return (0);
// }
