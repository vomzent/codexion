/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   codexion.h                                                               */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/01 18:25:57 by vcoevert                           404   */
/*   Updated: 2026/11/03 20:43:30 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <sys/time.h>
# include <pthread.h>

typedef struct	s_params {
	int	coders;
	int burnout;
	int compile;
	int debug;
	int refactor;
	int win_condition;
	int cooldown;
	int scheduler;
}	t_params;

typedef struct	s_dongle {
	pthread_mutex_t	use_lock;
	pthread_mutex_t	state_lock;
	int				state;
}	t_dongle;

typedef struct	s_coder {
	t_params			*params;
	int					id;
	int					status;
	pthread_mutex_t		scheduler_mutex;
	pthread_cond_t		scheduler_cond;
	t_dongle			*left_dongle;
	t_dongle			*right_dongle;
	struct timeval		last_compile;
	pthread_mutex_t		*printer_mutex;
	pthread_cond_t		*printer_cond;
}	t_coder;

int	get_ms_since_start(struct timeval start);
int	parse_arguments(t_params *prms, int argc, char **argv);
#endif
