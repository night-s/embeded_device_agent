#ifndef NET_H
#define NET_H

#include "collector.h"

// 网络模块初始化 建立TCP连接
int net_init(const char *ip, int port);

// 发送传感器数据包
int net_send_data(SensorData *data);

// 关闭连接
void net_close();

#endif
 