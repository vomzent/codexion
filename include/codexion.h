/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   codexion.h                                                               */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/01 18:25:57 by vcoevert                           404   */
/*   Updated: 2026/11/25 21:00:35 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <sys/time.h>
# include <pthread.h>

typedef struct s_params
{
	int				coders;
	int				burnout;
	int				sleep_times[3];
	int				win_condition;
	int				cooldown;
	int				scheduler;
}	t_params;

typedef struct s_queue_ticket
{
	int				coder_id;
	int				priority_val;
	pthread_mutex_t	*scheduler_mutex;
	pthread_cond_t	*scheduler_cond;
}	t_queue_ticket;

typedef struct s_shared
{
	pthread_mutex_t	shared_lock;
	struct timeval	program_start;
	t_params		prms;
	int				simulation_active;
}	t_shared;

typedef struct s_heap
{
	t_queue_ticket	array[2];
	int				size;
}	t_heap;

typedef struct s_dongle
{
	t_shared		*shrd;
	pthread_mutex_t	use_lock;
	pthread_mutex_t	state_lock;
	pthread_cond_t	cooldown_activate;
	int				in_use;
	int				id;
	t_heap			heap;
}	t_dongle;

typedef struct s_coder
{
	t_shared			*shrd;
	int					id;
	pthread_mutex_t		scheduler_mutex;
	pthread_cond_t		scheduler_cond;
	t_dongle			*dongles[2];
	struct timeval		last_compile;
}	t_coder;

int				get_ms_since_timestamp(struct timeval time);
struct timespec	get_timespec_from_ms(int ms);
int				parse_arguments(t_shared *shrd, int argc, char **argv);
void			*cdx_malloc(size_t nmemb, size_t size);
t_coder			*create_coder_structs(t_shared *shrd, t_dongle *dongles);
int				locked_print(t_shared *shrd, int coder_id, char state);
void			*coder_main(void *arg);
char			*cdx_itoa(int n);
void			*cdx_memset(void *s, int c, size_t n);
t_dongle		*create_dongle_structs(t_shared *s);
int				dongle_struct_destroy(t_dongle *dongles, int amount);
void			*dongle_main(void *arg);
int				get_simulation_active(t_shared *shrd);
void			set_simulation_active(t_shared *shrd, int value);

//coder_utils.c
int				coder_ms_to_burnout(t_coder *self);
void			coder_unlock_dongle(t_dongle *dongle);
int				coder_struct_destroy(t_coder *coders, int amount);

//priority_queue.c
void			add_to_queue(t_coder *self, t_dongle *dongle);
void			remove_from_queue(t_dongle *dongle);
int				first_in_queue(t_dongle *dongle, t_coder *coder);
int				coder_in_queue(t_coder *coder, t_dongle *dongle);
#endif
