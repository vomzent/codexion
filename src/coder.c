/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   coder.c                                                                  */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 11:20:51 by vcoevert                           404   */
/*   Updated: 2026/11/04 13:53:52 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <codexion.h>
// from codexion import t_params, t_coder, pthread_mutex_init

t_coder	*create_coder_structs(t_params *prms)
{
	t_coder *const	coders = ft_malloc(prms->coders, sizeof(t_coder));
	int				i;
	
	if (!coders)
		return (coders);
	i = -1;
	while (++i < prms->coders)
	{
		coders[i].params = prms;
		coders[i].id = i + 1;
		coders[i].status = 0;
		coders[i].last_compile = prms->program_start;
		coders[i].left_dongle = 0;
		coders[i].right_dongle = 0;
		coders[i].printer_mutex = 0;
		coders[i].printer_cond = 0;
		if (pthread_mutex_init(&coders[i].scheduler_mutex, 0) != 0)
			break;
		if (pthread_cond_init(&coders[i].scheduler_cond, 0) != 0)
			break;
	}
	// TODO: free coders if something goes wrong
	// if (i < prms->coders)
	// {
	// 	pthread_mutex_destroy($coders[i].scheduler_mutex);
	// 	pthread_cond_destroy($coders[i].scheduler_cond);
	// 	i--;
	// 	ret = -1;
	// }
	return (coders);
}
