typedef enum {
	LOG_INFO, 
	LOG_WARNING,
	LOG_ERROR,
	LOG_CRITICAL, 
} Log_Level;

///////////////////////////////////////////////////////////////////////////////////
/// Level level: this is an enum defined above.
/// char *msg  : pointer to a string that contains the log message.
/// int fd     : file decriptor for the log file. Where this is being recorded.
///////////////////////////////////////////////////////////////////////////////////


int log_error(Log_Level log_level, char *msg, int fd);
