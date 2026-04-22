#include <stdio.h>
#include <string.h>
#include "config.h"

// 赋初始默认值（防呆设计：万一读不到文件，程序也不会死）
AppConfig g_config = {"127.0.0.1", 8080, 3}; 

int config_load(const char *filepath) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        printf("[Config] 警告: 找不到 %s，将使用默认配置！\n", filepath);
        return -1;
    }

    char line[256];
    // 循环读取每一行
    while (fgets(line, sizeof(line), fp)) {
        // 利用 sscanf 提取等号后面的值
        sscanf(line, "SERVER_IP=%s", g_config.server_ip);
        sscanf(line, "SERVER_PORT=%d", &g_config.server_port);
        sscanf(line, "SAMPLE_RATE=%d", &g_config.sample_rate);
    }
    
    fclose(fp);
    return 0;
}