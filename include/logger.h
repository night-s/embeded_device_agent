#ifndef LOGGER_H
#define LOGGER_H

typedef enum { LOG_INFO, LOG_ERROR } LogLevel;

int logger_init(const char *log_path);
// 这是一个变参函数，用法和 printf 一模一样
void logger_write(LogLevel level, const char *fmt, ...);
void logger_close();

#endif