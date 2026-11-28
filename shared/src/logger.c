#include "logger.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

///////////////////////////////////////////////
/// Name: log_level_name
/// Description: converts the enum Log_Level into
/// 	human readable text
/// Inputs:
/// 	Log_Level level
/// Outputs:
/// 	Human readable string
///////////////////////////////////////////////
static const char *log_level_name(Log_Level level) {
	switch (level) {
		case LOG_INFO:			return "INFO";
		case LOG_WARNING:		return "WARNING";
		case LOG_ERROR:			return "ERROR";
		case LOG_CRITICAL:	return "CRITICAL";
		default:						return "UNKNOWN"; 
	}
}

///////////////////////////////////////////////
/// Name: init_logging
/// Description: creates or connects to a log file
/// Inputs:
/// 	char *path: path to logfile
/// Outputs:
/// 	file discriptor
///////////////////////////////////////////////
#define MAX_PATH_LEN 255
#define LOG_NAME "server.log"


int init_logging(char * path) {
	char log_path[MAX_PATH_LEN];
	int len = snprintf(log_path, sizeof log_path, "%s/%s", path, LOG_NAME);
	if (len < 0)
		return -1;
	if ((size_t)len >= sizeof log_path) {
		errno = ENAMETOOLONG;
		return -1;
	}

	int log_fd = open(log_path, O_WRONLY | O_CREAT | O_APPEND, 0644);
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

#define MAX_LOG_SIZE 200 // just picked 200 on a whim
#define MAX_TIME_STR_BUF_LEN 11 // using YYYY-mm-dd plus the /0 is 11 bytes

int logger(Log_Level Level, char *msg, int fd) {
	int status = -1;

	if (fd == -1) {
		printf("logging file not found.\n");
		// TODO: I don't think that 'not finding the log file' should crash
		// the program. Maybe this forces a secondary log file to be generated 
		// in the files root dir? Or it could just force open the log file...
		// I could also have the init_logging put the log path into a global 
		// var.
		return -1;
	}

	// log buffer
	char log_msg[MAX_LOG_SIZE];

	// get the parts of the message set up
	// time 
	
	time_t now = time(NULL);
	struct tm *local = localtime(&now);
	char time_str_buf[MAX_TIME_STR_BUF_LEN];
	strftime(time_str_buf, sizeof time_str_buf, "%Y-%m-%d", local);

	// time_str_buf can now be added to the final log msg.

	// assemble the log string
	int log_len = snprintf(log_msg, sizeof log_msg, "%s, %s, %s\n", time_str_buf, log_level_name(Level), msg); 
	if (log_len < 0 || (size_t)log_len >= sizeof log_msg) {
		return -1;
	}


	ssize_t b_written = write(fd, log_msg, (size_t)log_len);

	// check func and return status
	if (b_written != log_len) {
		printf("error: did not write log\n");
		return -1;
	}
	status = 1;

	return status;
}
