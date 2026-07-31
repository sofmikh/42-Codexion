/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:16:50 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 11:02:46 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
'stop_flag' is a shared variable - lock a padlock 
before reading it to avoid memory conflicts.
0 means keep playing, 1 means game over
 */
int	check_stop(t_config *cfg)
{
	int	ret;

	pthread_mutex_lock(&cfg->stop_lock);
	ret = cfg->stop_flag;
	pthread_mutex_unlock(&cfg->stop_lock);
	return (ret);
}

/*
 * Checks if a specific coder has died from burnout.
 */
static int	is_dead(t_coder *c)
{
	long	time_now;
	long	last_start;

	pthread_mutex_lock(&c->coder_lock);
	last_start = c->last_compile_start;
	pthread_mutex_unlock(&c->coder_lock);
	time_now = get_time_ms();
	if (time_now - last_start >= c->config->t_burnout)
		return (1);
	return (0);
}

/*
 * Checks if ALL players have reached the target number of compiles.
 */
static int	check_all_compiles(t_coder *coders, int num)
{
	int	i;
	int	done;

	if (coders[0].config->num_compiles == -1)
		return (0);
	i = 0;
	done = 1;
	while (i < num)
	{
		pthread_mutex_lock(&coders[i].coder_lock);
		if (coders[i].compiles_done < coders[i].config->num_compiles)
			done = 0;
		pthread_mutex_unlock(&coders[i].coder_lock);
		i++;
	}
	return (done);
}

/*
Announce death and trigger the global stop flag.
 */
static void	announce_death(t_config *cfg, int id)
{
	pthread_mutex_lock(&cfg->print_lock);
	if (!check_stop(cfg))
	{
		printf("%ld %d %s\n", get_time_ms() - cfg->start_time, id, MSG_BURNOUT);
		pthread_mutex_lock(&cfg->stop_lock);
		cfg->stop_flag = 1;
		pthread_mutex_unlock(&cfg->stop_lock);
	}
	pthread_mutex_unlock(&cfg->print_lock);
}

void	*monitor_routine(void *arg)
{
	t_coder	*coders;
	int		i;

	coders = (t_coder *)arg;
	while (!check_stop(coders[0].config))
	{
		i = -1;
		while (++i < coders[0].config->num_coders)
		{
			if (is_dead(&coders[i]))
			{
				announce_death(coders[0].config, coders[i].id);
				return (NULL);
			}
		}
		if (check_all_compiles(coders, coders[0].config->num_coders))
		{
			pthread_mutex_lock(&coders[0].config->stop_lock);
			coders[0].config->stop_flag = 1;
			pthread_mutex_unlock(&coders[0].config->stop_lock);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
