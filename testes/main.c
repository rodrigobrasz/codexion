#include "codex.h"
#include <stdlib.h>

void *myturn(void *arg)
{
	while (1)
	{
		write(1, "rodrigo\n", 8);
		sleep(1);
	}
	return NULL;
}

void your_turn()
{
	while(1)
	{
		write(1, "caetano\n", 8);
		sleep(2);
	}
}


int main()
{
	int res = atoi("-3");
	printf("%d", res);
//	int i = 150;
//
//	t_core *core;
//	core->id = i;
//	pthread_create(&core->thread, NULL, myturn, &core);
//	your_turn();
}