#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include "logger.h"

static FILE *log_fp = NULL;

int logger_init(const char *log_path) {
    log_fp = fopen(log_path, "a"); // "a" 模式：追加写入，不覆盖以前的日记
    if (!log_fp) return -1;
    return 0;
}

void logger_write(LogLevel level, const char *fmt, ...) {
    if (!log_fp) return;
    
    // 1. 获取当前系统时间
    time_t now;
    time(&now);
    struct tm *tinfo = localtime(&now);
    char time_buf[64];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tinfo);
    
    // 2. 打印时间戳和日志级别
    const char *level_str = (level == LOG_ERROR) ? "ERROR" : "INFO";
    fprintf(log_fp, "[%s] [%s] ", time_buf, level_str);
    
    // 3. 处理像 printf 一样的变长参数 (比如 %d, %s)
    va_list args;
    va_start(args, fmt);
    vfprintf(log_fp, fmt, args);
    va_end(args);
    
    fprintf(log_fp, "\n");
    
    // 4. 极其重要：强制立刻刷入磁盘！防止断电丢失
    fflush(log_fp); 
}

void logger_close() {
    if (log_fp) fclose(log_fp);
}