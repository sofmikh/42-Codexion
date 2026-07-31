/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_logs.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:58:48 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 10:58:50 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
gettimeofday - gives us the time in seconds and microseconds,
and we do the math to convert it all into a single millisecond 
value*/
long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

/*
Use the global 'print_lock' to avoid printing collapse
*/
void	print_log(t_config *cfg, int id, char *msg)
{
	long	time_now;

	pthread_mutex_lock(&cfg->print_lock);
	if (!check_stop(cfg))
	{
		time_now = get_time_ms() - cfg->start_time;
		printf("%ld %d %s\n", time_now, id, msg);
	}
	pthread_mutex_unlock(&cfg->print_lock);
}

/*
Sleep for 0.5ms chunks.
After every chunk, we check the clock
*/
void	ft_usleep(long ms, t_config *cfg)
{
	long	start;

	start = get_time_ms();
	while ((get_time_ms() - start) < ms)
	{
		if (check_stop(cfg))
			break ;
		usleep(500);
	}
}
