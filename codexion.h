/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   codexion.h                                                               */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/01 18:25:57 by vcoevert                           404   */
/*   Updated: 2026/11/02 12:38:19 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include "sys/time.h"

typedef struct s_codex {
	int	coders;
	int burnout;
	int compile;
	int debug;
	int refactor;
	int win_condition;
	int cooldown;
	int scheduler;
}	t_codex;

int	get_ms_since_start(struct timeval start);
int	parse_arguments(t_codex *cdx, int argc, char **argv);
#endif
