#ifndef __SERIAL_H__
#define __SERIAL_H__

#include <cstring> 
#include <iostream>
#include <string>
#include <random>

#include <stdio.h>  
#include <stdlib.h>  
#include <string.h>  
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <pthread.h>

#include "util/Log.h"

class Serial {

public:
    int fd;  
    const char* SERIAL_TAG = "SERIAL";   

    /*
     * @brief 打开并配置串口
     * @param device 串口设备路径，如 "/dev/ttyUSB0" baud_rate 波特率，如 9600, 115200
     * @return 成功返回文件描述符，失败返回 -1
     */
    virtual int openSerial(const char *device, int baudRate);

    /*
     * @brief 串口通信测试
     * @param device 串口设备路径，如 "/dev/ttyUSB0"
     * @param testCount 测试次数
     * @param reCount 重试次数
     * @param reCountTime 重试间隔时间，单位us
     * @return 成功返回 true，失败返回 false
     */
    virtual bool serialTest(const char *device, int reCount = 3, int reCountTimeUs = 1000000, int testCount = 10);

    virtual bool serial485Test(std::vector<std::string>& deviceList, std::vector<bool>& sendResult, std::vector<bool>& recvResult, int testCount = 10);
    virtual bool serial485TestRetry(std::vector<std::string>& deviceList, std::vector<bool>& sendResult, std::vector<bool>& recvResult, 
                                int reCount = 3, int reCountTimeUs = 1000000, int testCount = 10);

    virtual bool serialCanTest(std::vector<std::string>& deviceList, std::vector<bool>& sendResult, std::vector<bool>& recvResult, int testCount = 10);
    virtual bool serialCanTestRetry(std::vector<std::string>& deviceList, std::vector<bool>& sendResult, std::vector<bool>& recvResult, 
                                int reCount = 3, int reCountTimeUs = 1000000, int testCount = 10);


private:

};

#endif