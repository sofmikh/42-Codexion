/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:15:58 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 10:16:02 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*Saves input into a structure
Creates mutexes: terminal, burnouts, deadlocks*/
int	init_config(t_config *cfg, int argc, char **argv)
{
	cfg->num_coders = ft_atoi(argv[1]);
	cfg->t_burnout = ft_atoi(argv[2]);
	cfg->t_compile = ft_atoi(argv[3]);
	cfg->t_debug = ft_atoi(argv[4]);
	cfg->t_refactor = ft_atoi(argv[5]);
	if (argc == 9)
		cfg->num_compiles = ft_atoi(argv[6]);
	cfg->dongle_cooldown = ft_atoi(argv[7]);
	if (ft_strcmp(argv[8], "edf") == 0)
		cfg->is_edf = 1;
	else
		cfg->is_edf = 0;
	cfg->stop_flag = 0;
	cfg->start_time = get_time_ms();
	pthread_mutex_init(&cfg->print_lock, NULL);
	pthread_mutex_init(&cfg->stop_lock, NULL);
	pthread_mutex_init(&cfg->arbiter_lock, NULL);
	pthread_cond_init(&cfg->arbiter_cond, NULL);
	return (1);
}

/*
Places the USB dongles on the table
Allocates memory for them, gives them an ID,
	and sets up a waiting queue for each one.
 */
int	init_dongles(t_dongle **dongles, t_config *cfg)
{
	int	i;

	*dongles = malloc(sizeof(t_dongle) * cfg->num_coders);
	if (!(*dongles))
		return (0);
	i = 0;
	while (i < cfg->num_coders)
	{
		(*dongles)[i].id = i;
		(*dongles)[i].owner_id = -1;
		(*dongles)[i].available_at = 0;
		pthread_mutex_init(&(*dongles)[i].lock, NULL);
		pthread_cond_init(&(*dongles)[i].cond, NULL);
		if (!heap_init(&(*dongles)[i].queue, cfg->num_coders * 2, cfg->is_edf))
			return (0);
		i++;
	}
	return (1);
}

/*
Creates the players (Coders)
Assigns them their left and right dongles
 */
int	init_coders(t_coder **coders, t_dongle *dongles, t_config *cfg)
{
	int	i;

	*coders = malloc(sizeof(t_coder) * cfg->num_coders);
	if (!(*coders))
		return (0);
	i = 0;
	while (i < cfg->num_coders)
	{
		(*coders)[i].id = i + 1;
		(*coders)[i].first_d = &dongles[i];
		(*coders)[i].second_d = &dongles[(i + 1) % cfg->num_coders];
		(*coders)[i].config = cfg;
		(*coders)[i].compiles_done = 0;
		(*coders)[i].last_compile_start = cfg->start_time;
		pthread_mutex_init(&(*coders)[i].coder_lock, NULL);
		i++;
	}
	return (1);
}
