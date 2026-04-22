#ifndef CONFIG_H
#define CONFIG_H

// 定义一个结构体来存放我们的配置信息
typedef struct {
    char server_ip[64];
    int server_port;
    int sample_rate;
} AppConfig;

// 声明全局配置变量，让所有文件都能访问
extern AppConfig g_config;

// 声明初始化函数
int config_load(const char *filepath);

#endif