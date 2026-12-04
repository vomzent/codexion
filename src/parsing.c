/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   parsing.c                                                                */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/01 18:20:19 by vcoevert                           404   */
/*   Updated: 2026/12/04 19:52:14 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int	valid_int(char	*num)
{
	char	*n;

	n = num;
	if (!num || !*num)
		return (-1);
	while (*num)
	{
		if (*num < '0' || *num > '9')
			return (-1);
		num++;
	}
	return (atoi(n));
}

int	valid_ms(char *num)
{
	int	ret;

	ret = valid_int(num);
	if (ret > 1000)
		return (-1);
	return (ret);
}

int	ms_arguments(t_params *prms, char **argv)
{
	char	*err;

	err = 0;
	prms->sleep_times[0] = valid_ms(argv[3]);
	prms->sleep_times[1] = valid_ms(argv[4]);
	prms->sleep_times[2] = valid_ms(argv[5]);
	prms->sleep_times[3] = valid_ms(argv[3]) / 2;
	prms->cooldown = valid_ms(argv[7]);
	if (prms->sleep_times[0] == -1)
		err = "time to compile";
	if (prms->sleep_times[1] == -1)
		err = "time to debug";
	if (prms->sleep_times[2] == -1)
		err = "time to refactor";
	if (prms->cooldown == -1)
		err = "cooldown time";
	if (err)
	{
		fprintf(stderr,
			"Error: Invalid %s parameter. Must be int from 0 to 1000\n", err);
		return (-1);
	}
	return (0);
}

int	num_arguments(t_params *prms, char **argv)
{
	char	*err;

	err = 0;
	prms->coders = valid_int(argv[1]);
	prms->win_condition = valid_int(argv[6]);
	prms->burnout = valid_int(argv[2]);
	if (prms->coders == -1)
		err = "number of coders";
	if (prms->win_condition == -1)
		err = "number of compiles required";
	if (prms->burnout == -1)
		err = "time to burnout";
	if (err)
	{
		fprintf(stderr,
			"Error: Invalid %s parameter. Must be a positive integer\n", err);
		return (-1);
	}
	return (0);
}

int	parse_arguments(t_shared *shrd, int argc, char **argv)
{
	if (argc == 1 || argc != 9)
	{
		if (argc < 9 && argc != 1)
			fprintf(stderr, "Error: Missing parameters\n");
		if (argc > 9)
			fprintf(stderr, "Error: Too many parameters\n");
		fprintf(stderr, "Expected usage: %s coders burnout_ms ", argv[0]);
		fprintf(stderr, "compile_ms debug_ms refactor_ms compiles_required ");
		fprintf(stderr, "cooldown_ms scheduler\n");
		return (-1);
	}
	if (ms_arguments(&shrd->prms, argv) || num_arguments(&shrd->prms, argv))
		return (-1);
	if (!strcmp(argv[8], "fifo"))
		shrd->prms.scheduler = 0;
	else if (!strcmp(argv[8], "edf"))
		shrd->prms.scheduler = 1;
	else
	{
		fprintf(stderr, "Error: Invalid scheduler. Must be fifo or edf\n");
		return (-1);
	}
	shrd->simulation_active = 1;
	return (0);
}
