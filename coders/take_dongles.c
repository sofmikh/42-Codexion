/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   take_dongles.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:57:37 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 10:58:12 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	wait_cooldown(t_coder *c, t_dongle *f, t_dongle *s)
{
	while (get_time_ms() < f->available_at
		|| get_time_ms() < s->available_at)
	{
		if (check_stop(c->config))
			return (0);
		usleep(50);
	}
	print_log(c->config, c->id, MSG_DONGLE);
	print_log(c->config, c->id, MSG_DONGLE);
	return (1);
}

int	take_dongles(t_coder *c)
{
	t_dongle	*f;
	t_dongle	*s;

	f = c->first_d;
	s = c->second_d;
	if (f->id > s->id)
	{
		f = c->second_d;
		s = c->first_d;
	}
	pthread_mutex_lock(&c->config->arbiter_lock);
	enqueue_req(c, f, s);
	if (!arbiter_wait(c, f, s))
	{
		pthread_mutex_unlock(&c->config->arbiter_lock);
		return (0);
	}
	pthread_mutex_unlock(&c->config->arbiter_lock);
	return (wait_cooldown(c, f, s));
}
