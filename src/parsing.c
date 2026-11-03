/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   parsing.c                                                                */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/01 18:20:19 by vcoevert                           404   */
/*   Updated: 2026/11/02 12:50:06 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
// from codexion.h import t_codex
#include <stdlib.h>
//from stdlib import atoi
#include <stdio.h>
//from stdio import fprintf
#include <string.h>
//from string import strcmp

int	valid_int(char	*num)
{
	char	*n;

	n = num;
	if (!num || !*num)
		return (-1);
	while (*num) {
		if (*num < '0' || *num > '9')
			return (-1);
		num++;
	}
	return (atoi(n));
}

int valid_ms(char *num)
{
	int	ret;

	ret = valid_int(num);
	if (ret > 1000)
		return (-1);
	return (ret);
}

int ms_arguments(t_codex *cdx, char **argv)
{
	char	*err;

	err = 0;
	cdx->burnout = valid_ms(argv[2]);
	cdx->compile = valid_ms(argv[3]);
	cdx->debug = valid_ms(argv[4]);
	cdx->refactor = valid_ms(argv[5]);
	cdx->cooldown = valid_ms(argv[7]);
	if (cdx->burnout == -1)
		err = "burnout";
	if (cdx->compile == -1)
		err = "compile";
	if(cdx->debug == -1)
		err = "debug";
	if (cdx->refactor == -1)
		err = "refactor";
	if (cdx->cooldown == -1)
		err = "cooldown";
	if (err)
	{
		fprintf(stderr, "Error: Invalid %s parameter. Must be int between 0 and 1000\n", err);
		return (-1);
	}
	return (0);
}

int	num_arguments(t_codex *cdx, char **argv)
{
	char	*err;

	err = 0;
	cdx->coders = valid_int(argv[1]);
	cdx->win_condition = valid_int(argv[6]);
	if (cdx->coders == -1)
		err = "number of coders";
	if (cdx->win_condition == -1)
		err = "number of compiles required";
	if (err)
	{
		fprintf(stderr, "Error: Invalid %s parameter. Must be a positive integer\n", err);
		return (-1);
	}
	return (0);
}

int	parse_arguments(t_codex *cdx, int argc, char **argv)
{
	if (argc != 9)
	{
		fprintf(stderr, "Error: Missing arguments\n");
		return (-1);
	}
	if (ms_arguments(cdx, argv) == -1)
		return (-1);
	if (num_arguments(cdx, argv) == -1)
		return (-1);
	if (!strcmp(argv[8], "fifo"))
		cdx->scheduler = 0;
	else if (!strcmp(argv[8], "edf"))
		cdx->scheduler = 1;
	else
	{
		fprintf(stderr, "Error: Invalid scheduler. Must be fifo or edf\n");
		return (-1);
	}
	return (0);
}
