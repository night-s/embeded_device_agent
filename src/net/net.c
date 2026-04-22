#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include"../../include/net.h"
#include"../../include/logger.h"

static int sockfd = -1;

int net_init(const char *ip, int port){
    // 1. 创建TCP套接字 (买手机)
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd<0){
        logger_write(LOG_ERROR, "Socket 创建失败!");
        return -1;
    }

    // 2. 配置服务器地址结构体 (存号码)
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    if(inet_pton(AF_INET, ip, &server_addr.sin_addr) <= 0){
        logger_write(LOG_ERROR, "IP地址格式错误：%s",ip);
        return -1;
    }
    
    // ==========================================
    // 这里是你漏掉的第 3 步：发起真正的连接请求 (拨号)
    // ==========================================
    logger_write(LOG_INFO, "正在发起真正的 TCP 拨号，目标 %s:%d ...", ip, port);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        logger_write(LOG_ERROR, "拨号失败！无法连接到服务器。");
        close(sockfd);
        sockfd = -1;
        return -1;
    }
    
    logger_write(LOG_INFO, "TCP连接成功！");
    return 0;
}

int net_send_data(SensorData *data){
    if(sockfd <0 || !data) return -1;

    // 将结构体格式化为JSON风格的字符串 工业常用
    char payload[256];
    snprintf(payload, sizeof(payload),
                "{\"timestamp\":%ld, \"temp\":%.2f, \"volt\":%.2f, \"status\":%d}\n",
                data->timestamp, data->temperature, data->voltage, data->status_code
                );
    
    // 发送数据 (MSG_NOSIGNAL 防止服务器断开时触发 SIGPIPE 导致程序崩溃)
    int ret = send(sockfd, payload, strlen(payload), MSG_NOSIGNAL);
    if(ret<0){
        logger_write(LOG_ERROR, "数据发送失败！连接可能已断开。");
        return -1;
    }
    return 0;
}

void net_close(){
    if(sockfd >= 0){
        close(sockfd);
        sockfd = -1;
        logger_write(LOG_INFO, "网络连接已关闭。");
    }
}