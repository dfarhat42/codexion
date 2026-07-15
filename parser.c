/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 13:25:58 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/15 15:33:32 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "codexion.h"
#include <string.h>
#include <limits.h>

int	error(void)
{
	printf("Error");
	return (0);
}

int	is_int_in_range(const char *str)
{
	int		i;
	long	result;

	i = 0;
	result = 0;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		result = result * 10 + (str[i] - '0');
		if (result > INT_MAX)
			return (0);
		i++;
	}
	return (1);
}

int	validate_numbers(t_config *config)
{
	if (config->number_of_coders < 1)
		return (0);
	if (config->time_to_burnout <= 0)
		return (0);
	if (config->time_to_compile <= 0)
		return (0);
	if (config->time_to_debug <= 0)
		return (0);
	if (config->time_to_refactor <= 0)
		return (0);
	if (config->number_of_compiles_required < 1)
		return (0);
	if (config->dongle_cooldown < 0)
		return (0);
	return (1);
}

int	fill_struct(char **argv, t_config *config)
{
	if (strcmp(argv[8], "fifo") == 0)
		config->scheduler = 0;
	else if (strcmp(argv[8], "edf") == 0)
		config->scheduler = 1;
	else
		return (0);
	config->number_of_coders = atoi(argv[1]);
	config->time_to_burnout = atoi(argv[2]);
	config->time_to_compile = atoi(argv[3]);
	config->time_to_debug = atoi(argv[4]);
	config->time_to_refactor = atoi(argv[5]);
	config->number_of_compiles_required = atoi(argv[6]);
	config->dongle_cooldown = atoi(argv[7]);
	return (1);
}

int	parse(char **argv, int argc, t_config *config)
{
	int	i;

	i = 1;
	if (argc != 9)
		return (error());
	while (i < 8)
	{
		if (!is_entirely_int(argv[i]) || !is_int_in_range(argv[i]))
			return (error());
		i++;
	}
	if (!fill_struct(argv, config))
		return (error());
	if (!validate_numbers(config))
		return (error());
	return (1);
}
