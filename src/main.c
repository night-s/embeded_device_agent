#include <stdio.h>
#include <unistd.h>
#include <pthread.h>  // 多线程库
#include "logger.h"
#include "config.h"
#include "collector.h"
#include "net.h"

// 1. 定义一个“全局信箱”来存放最新的一条数据
SensorData g_latest_data;

// 2. 定义一把“互斥锁”，保护信箱
pthread_mutex_t data_mutex = PTHREAD_MUTEX_INITIALIZER;

// ==========================================
// 工人 A：数据采集线程 (不管网络，死循环采集)
// ==========================================
void *collector_thread_func(void *arg) {
    logger_write(LOG_INFO, "[采集线程] 启动成功...");
    SensorData temp_data;
    
    while(1) { 
        if (collector_read(&temp_data) == 0) {
            // 上锁 -> 写数据 -> 解锁
            pthread_mutex_lock(&data_mutex);
            g_latest_data = temp_data; 
            pthread_mutex_unlock(&data_mutex);
            
            logger_write(LOG_INFO, "[采集线程] 成功采集新数据 (温度:%.2f)", temp_data.temperature);
        } else {
            logger_write(LOG_ERROR, "[采集线程] 传感器读取失败！");
        }
        
        sleep(g_config.sample_rate);
    }
    return NULL;
}

// ==========================================
// 工人 B：网络发送线程 (Day 10 终极进化版：带断线重连)
// ==========================================
void *network_thread_func(void *arg) {
    logger_write(LOG_INFO, "[网络线程] 启动成功...");
    SensorData data_to_send;
    
    while(1) {
        // 1. 安全地从信箱拿取数据 (快进快出)
        pthread_mutex_lock(&data_mutex);
        data_to_send = g_latest_data;
        pthread_mutex_unlock(&data_mutex);
        
        // 2. 只有当信箱里有真数据时，才发送
        if (data_to_send.timestamp > 0) {
            
            // 💥 Day 10 核心逻辑：检测发送是否失败
            if (net_send_data(&data_to_send) != 0) {
                logger_write(LOG_ERROR, "[网络线程] 检测到连接断开，准备触发重连机制...");
                
                // 步骤A：拔掉坏掉的网线 (清理旧的 Socket)
                net_close(); 
                
                // 步骤B：进入“抢救模式”死循环
                while(1) {
                    sleep(3); // 等待 3 秒再重试，防止疯狂拨号卡死 CPU
                    logger_write(LOG_INFO, "[网络线程] 正在尝试重新连接服务器 %s:%d ...", g_config.server_ip, g_config.server_port);
                    
                    // 重新调用初始化函数拨号
                    if (net_init(g_config.server_ip, g_config.server_port) == 0) {
                        logger_write(LOG_INFO, "🎉 [网络线程] 重连成功！恢复数据上报。");
                        break; // 连上了！打碎循环，回到外层的正常发送流程
                    }
                }
            }
        }
        
        // 网络线程的独立节奏
        sleep(g_config.sample_rate);
    }
    return NULL;
}

// ==========================================
// 主函数：调度员 (只负责启动，不干脏活)
// ==========================================
int main() {
    logger_init("/var/log/agent.log");
    config_load("/etc/device_agent/config.ini");
    collector_init();
    
    // 首次启动网络连接
    if (net_init(g_config.server_ip, g_config.server_port) != 0) {
        logger_write(LOG_ERROR, "首次网络初始化失败，但我们将继续启动采集，等待网络恢复...");
    }

    g_latest_data.timestamp = 0;

    logger_write(LOG_INFO, "====== Device Agent 核心引擎启动 (带断线重连) ======");

    // 创建两个工作线程
    pthread_t thread_collector, thread_network;
    
    if (pthread_create(&thread_collector, NULL, collector_thread_func, NULL) != 0) {
        logger_write(LOG_ERROR, "采集线程创建失败！");
        return -1;
    }
    
    if (pthread_create(&thread_network, NULL, network_thread_func, NULL) != 0) {
        logger_write(LOG_ERROR, "网络线程创建失败！");
        return -1;
    }

    // 主线程进入休眠，永远不退出，做个安静的守望者
    while(1) {
        sleep(60); 
    }

    return 0;
}