/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smikhail  <smikhail@student.42madrid.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 10:07:19 by smikhail          #+#    #+#             */
/*   Updated: 2026/05/03 11:23:10 by smikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define MSG_DONGLE "has taken a dongle"
# define MSG_COMPILE "is compiling"
# define MSG_DEBUG "is debugging"
# define MSG_REFACTOR "is refactoring"
# define MSG_BURNOUT "burned out"

/*
 This structure represents a single request from a coder to use a dongle.
 It holds the ID of the coder, when they made the request, and
 when they will burn out.
 */
typedef struct s_request
{
	int				coder_id;
	long			req_time;
	long			deadline;
}					t_request;

/*
This structure is a priority queue used by the scheduler.
It organizes the 's_request' structs to determine who gets a dongle next,
based on either FIFO or EDF rules.
 */
typedef struct s_heap
{
	t_request		*data;
	int				size;
	int				capacity;
	int				is_edf;
}					t_heap;

/*
This structure represents a single USB dongle.
It contains a mutex to protect its state, the ID of the current owner,
a time when it will be available again (cooldown), and a queue of
waiting requests.
 */
typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	int				owner_id;
	long			available_at;
	t_heap			queue;
}					t_dongle;

/*
This structure holds the global configuration for the simulation.
It stores all the input arguments and global mutexes used by all threads.
 */
typedef struct s_config
{
	int				num_coders;
	int				t_burnout;
	int				t_compile;
	int				t_debug;
	int				t_refactor;
	int				num_compiles;
	int				dongle_cooldown;
	int				is_edf;
	int				stop_flag;
	long			start_time;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	stop_lock;
	pthread_mutex_t	arbiter_lock;
	pthread_cond_t	arbiter_cond;
}					t_config;

/*
 This structure represents a single Coder (programmer).
 It holds references to their specific dongles, their configuration,
 their personal stats (compiles done, last compile time), and their thread ID.
 */
typedef struct s_coder
{
	int				id;
	t_dongle		*first_d;
	t_dongle		*second_d;
	t_config		*config;
	int				compiles_done;
	long			last_compile_start;
	pthread_t		thread;
	pthread_mutex_t	coder_lock;
}					t_coder;

/* utils.c */
int					ft_atoi(const char *str);
int					ft_strcmp(const char *s1, const char *s2);
int					is_valid_args(int argc, char **argv);

/* time_logs.c */
long				get_time_ms(void);
void				print_log(t_config *cfg, int id, char *msg);
void				ft_usleep(long ms, t_config *cfg);

/* init.c */
int					init_config(t_config *cfg, int argc, char **argv);
int					init_dongles(t_dongle **dongles, t_config *cfg);
int					init_coders(t_coder **coders, t_dongle *dongles,
						t_config *cfg);

/* heap.c */
int					heap_init(t_heap *h, int capacity, int is_edf);
void				heap_free(t_heap *h);
int					compare_req(t_request a, t_request b, int is_edf);
void				swap_req(t_request *a, t_request *b);
int					heap_push(t_heap *h, t_request req);

/*heap_two.c*/
void				heapify(t_heap *h, int i);
int					heap_pop(t_heap *h, t_request *out);

/* scheduler.c */
int					can_take_both(t_coder *c, t_dongle *f, t_dongle *s);
int					arbiter_wait(t_coder *c, t_dongle *f, t_dongle *s);
void				enqueue_req(t_coder *c, t_dongle *f, t_dongle *s);
void				release_dongles(t_coder *c);

/*take_dongles.c*/
int					take_dongles(t_coder *c);

/* routine.c */
void				*coder_routine(void *arg);

/* monitor.c */
void				*monitor_routine(void *arg);
int					check_stop(t_config *cfg);

#endif
