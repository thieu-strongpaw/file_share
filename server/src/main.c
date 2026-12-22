// server/src/main.c

#include <arpa/inet.h>
#include <endian.h>
#include <errno.h>
#include <inttypes.h>
#include <netdb.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "fs_core_init.h"
#include "handle_client.h"
#include "logger.h"

// Signal handler. runs when process exit.
// Dont forget to save errno.
 
static void handle_sigchld(int sig)
{
	int saved_errno = errno;

	(void)sig; // casting this to void tells the compiler that we disregard it. 
						 // The value we want is in SIGCHLD

	while(waitpid(-1, NULL, WNOHANG) > 0)
	{
		// reap all terminated children
		// Bit weird that the body of this
		// loop is empty, the work is being 
		// done by waitpid. Terminated children can 
		// 'pile up' while exiting and 
		// this should  make sure that happens
	}

	errno = saved_errno;

}


int main(void)
{

	// initialize the logger
	#define LOG_PATH "/home/thieu/file_share/log/"
	int log_fd = init_logging(LOG_PATH);
	int log_status = logger(LOG_INFO, "Logging initialized", log_fd);

	int server_fd = fs_core_init(); // sets up address and starts listening.

	if (server_fd == -1)
	{
		printf("fs_core_init failed.");
	}

	// Would it make sense to have a function that takes care of printing to the terminal?
	// I think that there is an argumenet that having a central engine to drive the the UI
	// could be usefull. 

	// We need to register the signal handler to reap children process
	
	struct sigaction sa = {0}; // sigaction structs give the interface to add signals.

	sa.sa_handler = handle_sigchld; // gives the sigaction struct our function
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART | SA_NOCLDSTOP; // SA_RESTART lets accept() and other functions restart, SA_NOCLDSTOP prevents suspend and resume to notify SIGCHLD

	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction");
		close(server_fd);
		close(log_fd);
		return EXIT_FAILURE;
	}


	printf("Waiting for connection...\n");

	for(;;)
	{
	int client_fd;

	client_fd = accept(server_fd, NULL, NULL);
	if (client_fd == -1)
	{
		perror("accept");
		continue;
	};

	pid_t p = fork();

	if(p == -1){
		int saved_errno = errno;
		char buf[128];

		snprintf(buf, sizeof buf, "fork failed: %s", strerror(saved_errno));

		logger(LOG_ERROR, buf, log_fd);
		close(client_fd);
		continue;
	}

	if(p == 0){
		logger(LOG_INFO, "Handling clinet request", log_fd);
		// Chiled process
		close(server_fd);
		int handle_status = handle_client(client_fd);
		if (handle_status == -1)
		{
			fprintf(stderr, "Client request failed\n");
		}

		close(client_fd);
		//close the child process
		
		_exit(0);
		}
	char buf[128];
	snprintf(buf, sizeof buf, "Client connected; Pid: %d", p);
	log_status = logger(LOG_INFO, buf, log_fd);
	close(client_fd);

	}
	close(server_fd);

	return 0;

}
