#ifndef COLLECTOR_H
#define COLLECTOR_H

// 传感器数据包结构体
typedef struct {
    long timestamp;       // 采集时间戳
    float temperature;    // 摄氏度
    float voltage;        // 电池电压
    int status_code;      // 0:正常, 1:传感器异常
} SensorData;

// 初始化采集模块
int collector_init();

// 读取一次数据 (模拟驱动接口)
int collector_read(SensorData *data);

#endif