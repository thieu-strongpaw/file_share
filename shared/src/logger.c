#include "logger.h"
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

///////////////////////////////////////////////
/// Name: init_logging
/// Description: creates or connects to a log file
/// Inputs:
/// 	char *path: path to logfile
/// Outputs:
/// 	file discriptor
///////////////////////////////////////////////

int init_logging(char * path) {
	int log_fd = open("server.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (log_fd == -1) {
		perror("open server.log");
	}

	return log_fd;
}

///////////////////////////////////////////////
/// Name: logger
/// Description: adds a line to some logfile
/// /// Inputs:
/// 	char *msg: message for the log file. What happend?
/// Outputs:
/// 	-1 if error
/// 	0 or greater if success.
///////////////////////////////////////////////

int logger(Log_Level Level, char *msg, int fd) {
	if (fd == -1)

}
