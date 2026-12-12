

#ifndef CODEX_H
# define CODEX_H

#include <unistd.h>
#include <stdio.h>
#include <pthread.h>

typedef struct configs
{
	int			nb_coders;
	int			t_burnout;
	long		t_compile;
}	t_config;


void your_turn();
void *myturn(void *arg);


#endif