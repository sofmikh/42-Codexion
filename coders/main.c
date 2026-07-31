/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:16:18 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 11:02:18 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	free_arrays(t_config *cfg, t_dongle *dongles, t_coder *coders)
{
	int	i;

	if (dongles)
	{
		i = -1;
		while (++i < cfg->num_coders)
		{
			pthread_mutex_destroy(&dongles[i].lock);
			pthread_cond_destroy(&dongles[i].cond);
			heap_free(&dongles[i].queue);
		}
		free(dongles);
	}
	if (coders)
	{
		i = -1;
		while (++i < cfg->num_coders)
			pthread_mutex_destroy(&coders[i].coder_lock);
		free(coders);
	}
}

/*
Destroys all mutexes and frees memory to avoid leaks
 */
static void	free_all(t_config *cfg, t_dongle *dongles, t_coder *coders)
{
	free_arrays(cfg, dongles, coders);
	pthread_mutex_destroy(&cfg->print_lock);
	pthread_mutex_destroy(&cfg->stop_lock);
	pthread_mutex_destroy(&cfg->arbiter_lock);
	pthread_cond_destroy(&cfg->arbiter_cond);
}

static void	broadcast_all(t_config *cfg)
{
	pthread_mutex_lock(&cfg->arbiter_lock);
	pthread_cond_broadcast(&cfg->arbiter_cond);
	pthread_mutex_unlock(&cfg->arbiter_lock);
}

/*
 Handles the creation and joining of all threads
 */
static void	run_simulation(t_config *cfg, t_coder *c)
{
	pthread_t	monitor;
	int			i;

	i = -1;
	while (++i < cfg->num_coders)
		pthread_create(&c[i].thread, NULL, coder_routine, &c[i]);
	pthread_create(&monitor, NULL, monitor_routine, c);
	pthread_join(monitor, NULL);
	broadcast_all(cfg);
	i = -1;
	while (++i < cfg->num_coders)
		pthread_join(c[i].thread, NULL);
}

int	main(int argc, char **argv)
{
	t_config	cfg;
	t_dongle	*d;
	t_coder		*c;

	d = NULL;
	c = NULL;
	if (!is_valid_args(argc, argv))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	init_config(&cfg, argc, argv);
	if (!init_dongles(&d, &cfg) || !init_coders(&c, d, &cfg))
	{
		free_all(&cfg, d, c);
		return (1);
	}
	run_simulation(&cfg, c);
	free_all(&cfg, d, c);
	return (0);
}
