#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include"../../include/collector.h"


static float current_temp = 25.0f;
static float current_volt = 4.2f;

int collector_init(){
    //初始化 随机数种子
    srand(time(NULL));
    return 0;
}

int collector_read(SensorData *data){
    if(!data) return -1;
    // 1. 获取当前系统时间
    data->timestamp = (long)time(NULL);
    // 2. 模拟温度波动(-0.5 ~ 0.5)
    float delta = ((float)rand()/RAND_MAX) - 0.5f;
    current_temp += delta;

    // 限制合理工业区间
    if(current_temp > 40.0) current_temp = 35.0;
    if(current_temp < 10.0) current_temp = 15.0;
    data->temperature = current_temp;

    // 3. 模拟电压消耗 (每次读取降低一点点)
    current_volt -= 0.001f;
    if(current_volt < 3.3f) current_volt = 4.2f;
    data->voltage = current_volt;

    data->status_code = (rand() % 100 < 95) ? 0:1;

    return 0;
}