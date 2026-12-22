/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:37:51 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 14:40:26 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <pthread.h>
# include <stdio.h>
# include <limits.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>
# include <sys/time.h>

# define ARG_ERROR "Wrong number of arguments: Expected 9 arguments"
# define INT_ERROR "Invalid Number"
# define SCHEDULER "fifo"

typedef enum e_scheduler
{
	FIFO,
	EDF
}				t_scheduler;

typedef struct s_dongle	t_dongle;

typedef struct s_coders
{
	int				id;
	t_dongle		*right_dongle;
	t_dongle		*left_dongle;
	pthread_t		thread;
	struct s_sim	*sim;
	long long		last_compile_start;
	int				compile_count;
}					t_coder;

typedef struct s_node
{
	t_coder		*coder;
	long		priority;
	long		ticket;
}				t_node;

typedef struct s_heap
{
	t_node		*items;
	int			size;
	int			capacity;
	long		next_ticket;
}				t_heap;

typedef struct s_dongle
{
	int				id;
	long long		avaliable_at;
	int				occupied;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_heap			heap;
}				t_dongle;

typedef struct s_config
{
	int			time_to_burnout;
	int			n_coders;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			n_compiles_requiered;
	int			dongle_cooldown;
	char		*scheduler;
}				t_config;

typedef struct s_sim
{
	t_config		config;
	t_coder			*coders;
	t_dongle		*dongles;
	t_heap			pending;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	pthread_t		monitor_thread;
	long long		started_at;
	int				stopped;
	int				threads_created;
	int				monitor_started;
}					t_sim;

int			int_check(const char *str);
void		free_dongles(t_dongle *dongles, int n);
t_coder		*create_coders(t_sim *sim, t_dongle *dongles, int n);
t_dongle	*create_dongles(int n);
void		heap_clean(t_heap *heap);
int			heap_init(t_heap *heap, int capacity);
void		node_swap(t_node *a, t_node *b);
int			check_before(t_node *a, t_node *b);
void		queue_remove(t_heap *heap, t_coder *coder);
int			queue_push(t_heap *heap, t_coder *coder, long priority);
long long	get_ms_time(void);
void		log_burnout(t_sim *sim, int coder_id);
void		set_start(t_sim *sim);
int			is_stopped(t_sim *sim);
void		ft_sleep(t_sim *sim, int ms);
void		log_state(t_sim *sim, int id, const char *msg);
void		release_dongle(t_dongle *dongle, int cooldown);
long long	get_priority(t_coder *coder);
int			run_simulation(t_sim *sim);
void		*coder_routine(void *arg);
int			check_stop(t_sim *sim);
void		thread_wakeup(t_sim *sim);
int			take_dongle(t_dongle *dongle, t_coder *coder);
void		*monitor_routine(void *arg);
void		log_dongle(t_coder *coder, int dongle_id, const char *action);
void		log_compile(t_coder *coder);
void		start_log_compile(t_sim *sim, t_coder *coder);
void		print_config_error(void);
long long	pair_ready_at(t_coder *coder);
int			pair_is_free(t_coder *coder);
int			pair_is_turn(t_sim *sim, t_coder *coder);
void		wait_for_pair(t_sim *sim, t_coder *coder);
void		release_pair(t_coder *coder);
int			take_pair(t_coder *coder);
int			pair_can_start(t_sim *sim, t_coder *coder);
int			pair_is_turn(t_sim *sim, t_coder *coder);

#endif
