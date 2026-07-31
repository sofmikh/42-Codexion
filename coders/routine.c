/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:17:34 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 10:42:10 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	do_compile(t_coder *c)
{
	pthread_mutex_lock(&c->coder_lock);
	c->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&c->coder_lock);
	print_log(c->config, c->id, MSG_COMPILE);
	ft_usleep(c->config->t_compile, c->config);
	release_dongles(c);
	pthread_mutex_lock(&c->coder_lock);
	c->compiles_done++;
	pthread_mutex_unlock(&c->coder_lock);
}

/*
Extracted to save lines in the main routine
Handles scenario where there is only 1 coder and 1 dongle
 */
static void	*handle_single_coder(t_coder *c)
{
	pthread_mutex_lock(&c->first_d->lock);
	c->first_d->owner_id = c->id;
	pthread_mutex_unlock(&c->first_d->lock);
	print_log(c->config, c->id, MSG_DONGLE);
	ft_usleep(c->config->t_burnout + 10, c->config);
	return (NULL);
}

static int	reached_limit(t_coder *c)
{
	if (c->config->num_compiles == -1)
		return (0);
	if (c->compiles_done >= c->config->num_compiles)
		return (1);
	return (0);
}

static void	coder_rest(t_coder *c)
{
	print_log(c->config, c->id, MSG_DEBUG);
	ft_usleep(c->config->t_debug, c->config);
	print_log(c->config, c->id, MSG_REFACTOR);
	ft_usleep(c->config->t_refactor, c->config);
}

void	*coder_routine(void *arg)
{
	t_coder	*c;

	c = (t_coder *)arg;
	if (c->id % 2 == 0)
		usleep(15000);
	if (c->config->num_coders == 1)
		return (handle_single_coder(c));
	while (!check_stop(c->config))
	{
		if (!take_dongles(c))
			break ;
		if (check_stop(c->config))
		{
			release_dongles(c);
			break ;
		}
		do_compile(c);
		if (reached_limit(c))
			break ;
		coder_rest(c);
	}
	return (NULL);
}
