/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:52:31 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 11:21:46 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 Checks if the coder is at the very front of BOTH waiting lines
 (both dongles)
 We also check if the dongles are currently free (owner_id == -1)
 */
int	can_take_both(t_coder *c, t_dongle *f, t_dongle *s)
{
	if (f->owner_id != -1 || s->owner_id != -1)
		return (0);
	if (f->queue.size == 0 || f->queue.data[0].coder_id != c->id)
		return (0);
	if (s->queue.size == 0 || s->queue.data[0].coder_id != c->id)
		return (0);
	return (1);
}

/*
The waiting loop. The coder stays here until the contrary
 */
int	arbiter_wait(t_coder *c, t_dongle *f, t_dongle *s)
{
	t_request	dump;

	while (!check_stop(c->config))
	{
		pthread_mutex_lock(&f->lock);
		pthread_mutex_lock(&s->lock);
		if (can_take_both(c, f, s))
		{
			f->owner_id = c->id;
			s->owner_id = c->id;
			heap_pop(&f->queue, &dump);
			heap_pop(&s->queue, &dump);
			pthread_mutex_unlock(&s->lock);
			pthread_mutex_unlock(&f->lock);
			return (1);
		}
		pthread_mutex_unlock(&s->lock);
		pthread_mutex_unlock(&f->lock);
		pthread_cond_wait(&c->config->arbiter_cond, &c->config->arbiter_lock);
	}
	return (0);
}

/*
Packages the request and adds it to the waiting lines.
 */
void	enqueue_req(t_coder *c, t_dongle *f, t_dongle *s)
{
	t_request	r;

	r.coder_id = c->id;
	r.req_time = get_time_ms();
	pthread_mutex_lock(&c->coder_lock);
	r.deadline = c->last_compile_start + c->config->t_burnout;
	pthread_mutex_unlock(&c->coder_lock);
	pthread_mutex_lock(&f->lock);
	heap_push(&f->queue, r);
	pthread_mutex_unlock(&f->lock);
	pthread_mutex_lock(&s->lock);
	heap_push(&s->queue, r);
	pthread_mutex_unlock(&s->lock);
}

/*
Returns the dongles to the table and updates their cooldown timers.
 */
void	release_dongles(t_coder *c)
{
	pthread_mutex_lock(&c->config->arbiter_lock);
	pthread_mutex_lock(&c->first_d->lock);
	c->first_d->owner_id = -1;
	c->first_d->available_at = get_time_ms() + c->config->dongle_cooldown;
	pthread_mutex_unlock(&c->first_d->lock);
	pthread_mutex_lock(&c->second_d->lock);
	c->second_d->owner_id = -1;
	c->second_d->available_at = get_time_ms() + c->config->dongle_cooldown;
	pthread_mutex_unlock(&c->second_d->lock);
	pthread_cond_broadcast(&c->config->arbiter_cond);
	pthread_mutex_unlock(&c->config->arbiter_lock);
}
