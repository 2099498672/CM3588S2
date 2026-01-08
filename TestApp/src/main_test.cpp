#include <thread>
#include <iostream>
#include <signal.h>
#include <atomic>
#include <csignal>

#include "protocol/ProtocolParser.h"
#include "task/TaskQueue.h"
#include "task/TaskHandler.h"
#include "util/Timer.h"
#include "Uart.h"

#include "common/Constants.h"
#include "hardware/RkGenericBoard.h"
#include "project/BoardFactory.h"
#include "util/ZenityDialog.h"          // TODO : 临时使用zenity对话框，弹出提示，本对话框依赖桌面环境。要注意此程序启动时，需要在环境变量中指定DISPLAY=:0

std::atomic<bool> g_running(false);

void signalHandler(int signum) {
    std::cout << "收到信号 " << signum << "，准备退出..." << std::endl;
    g_running = false;
}

void receiveThread(Uart& uart, ProtocolParser& protocol, TaskQueue& taskQueue) {
    uint8_t buffer[1024];

    while (g_running) {
        ssize_t len = uart.receiveData(buffer, sizeof(buffer));
        if (len > 0) {
            protocol.writeBuffer(buffer, static_cast<uint16_t>(len));
            std::cout << "开始解析" << std::endl;
            for (ssize_t i = 0; i < len; ++i) {
                printf("%c", buffer[i]);
            }
            printf("\n");
            printf("\n");
            for (ssize_t i = 0; i < len; ++i) {
                printf("0x%x ", buffer[i]);
            }
            printf("\n");
            printf("\n");
        } 

        int parseResult = protocol.parseFrame();
        if (parseResult == 1) {
            // 解析成功，添加到任务队列
            Task task = protocol.getTask();
            taskQueue.push(task);
            std::cout << "任务入队" << std::endl;
            // std::cout << "收到新任务，类型: " << task.data["testType"].asString() << std::endl;
        }             
    }
}

void taskProcessingThread(TaskQueue& taskQueue, TaskHandler& taskHandler, std::unique_ptr<RkGenericBoard>& Board) {
    while (g_running) {
        Task task = taskQueue.pop();         
        taskHandler.processTask(task, Board);
    }
}

/*
sudo apt install make
sudo apt install libbluetooth*
sudo apt install libudev*
sudo apt install libusb-1.0-0-dev
sudo apt install libpng-dev
sudo apt install libasound2-dev
sudo apt install ffmpeg
sudo apt install make libbluetooth* libudev* libusb-1.0-0-dev libpng-dev libasound2-dev -y

scp -r fjl@192.168.30.3:
*/

int main() {
    std::unique_ptr<RkGenericBoard> Board = BoardFactory::create_board("CM3588_CMD3588V2");

    std::thread audioThread([Board = Board.get()]() {
        if (Board->findEventDevice() == false) {
            LogError("TestApp", "未找到音频输入设备，音频测试功能不可用");
            return;
        }
        while (true) {
            Board->selectAudioIn();
        }
    });
    audioThread.detach();

    std::thread ledShinkThread([Board = Board.get()]() {
        while (true) {
            Board->setRledStatus(LED_ON);
            sleep(1);
            Board->setRledStatus(LED_OFF);
            sleep(1);
        }
    });
    ledShinkThread.detach();

    // lsof | grep /dev/video | grep guvcview
    // Board->cameraCapturePng(Board->cameraidToInfo.at("cam0").devicePath.c_str(), Board->cameraidToInfo.at("cam0").outputFilePath.c_str());
    // Board->cameraCapturePng(Board->cameraidToInfo.at("cam1").devicePath.c_str(), Board->cameraidToInfo.at("cam1").outputFilePath.c_str());



    // std::vector<std::string> canDeviceList1 = { "can0", "can1", "can2"};
    // std::vector<bool> sendResult;
    // std::vector<bool> recvResult;
    // Board->serialCanTestRetry(canDeviceList1, sendResult, recvResult);
    // for (int i = 0; i < canDeviceList1.size(); ++i) {
    //     std::cout << "CAN 设备: " << canDeviceList1[i] 
    //               << ", 发送: " << (sendResult[i] ? "成功" : "失败") 
    //               << ", 接收: " << (recvResult[i] ? "成功" : "失败") 
    //               << std::endl;
    // }

    while(true);
    // std::string hwid;
    // Board->getHwId(hwid);
    // std::cout << "HWID: " << hwid << std::endl;

    // Board->getPcieSize();

    // Board->keyEventNamesToPath["adc-keys"] = "null";
    // Board->keyEventNamesToPath["febd0030.pwm"] = "null";
    // Board->waitForKeyPress();


    // ledShinkThread.detach();
    // std::string picturePixel;
    // Board->cameraTestCam0(picturePixel);
    // Board->cameraTestCam1(picturePixel);

    // Board->cameraidToInfo["cam0"] = { "cam0", "/dev/video22", "cam0_test.png" };
    // Board->cameraidToInfo["cam1"] = { "cam1", "/dev/video31", "cam1_test.png" };




    // Board->serialTest("/dev/ttyS0");

    // std::vector<std::string> canDeviceList1 = { "can0", "can1" };
    // std::vector<bool> sendResult;
    // std::vector<bool> recvResult;
    // Board->serialCanTestRetry(canDeviceList1, sendResult, recvResult);
    // for (int i = 0; i < canDeviceList1.size(); ++i) {
    //     std::cout << "CAN 设备: " << canDeviceList1[i] 
    //               << ", 发送: " << (sendResult[i] ? "成功" : "失败") 
    //               << ", 接收: " << (recvResult[i] ? "成功" : "失败") 
    //               << std::endl;
    // }


    // std::vector<std::string> canDeviceList = { "/dev/ttyS5", "/dev/ttyS6" };
    // std::vector<bool> sendResult485;
    // std::vector<bool> recvResult485;
    // Board->serial485TestRetry(canDeviceList, sendResult485, recvResult485);
    // for (int i = 0; i < canDeviceList.size(); ++i) {
    //     std::cout << "485 设备: " << canDeviceList[i] 
    //               << ", 发送: " << (sendResult485[i] ? "成功" : "失败") 
    //               << ", 接收: " << (recvResult485[i] ? "成功" : "失败") 
    //               << std::endl;
    // }

    // Board->lsusbGetVidPidInfo();

    // std::thread dpLanesThread([Board = Board.get()]() {
    //         int timeOut = 30; // 30秒超时
    //         while (timeOut--) {
    //             std::cout << "dp time out " << timeOut << std::endl;
    //             int ret = Board->typeCTest("/sys/class/typec/port0/orientation");
    //             sleep(1);
    //             if (ret == 1 || ret == 0) {
    //                 sleep(1);
    //                 int ret = Board->readDpLanes("/sys/devices/platform/fed80000.phy/dp_lanes");
    //                 std::cout << "readDpLanes ret = " << ret << std::endl;
    //                 if (ret == 4) {
    //                     std::cout << "dp lane 4" << std::endl;
    //                     break; 
    //                 } else {
    //                     std::cout << "dp lane " << ret << std::endl;
    //                 }
    //                 break; 
    //             }
    //         }
    //     });
    //     dpLanesThread.detach();

    // std::thread dpLanesShowThread([Board = Board.get()]() {
    //     int dpLanes = -1;
    //     while (true) {
    //         dpLanes = Board->readDpLanes();
    //         if (dpLanes < 0) {
    //             std::cerr << "读取DP Lanes失败" << std::endl;
    //         } else {
    //             std::cout << "当前DP Lanes: " << dpLanes << std::endl;
    //         }
    //         sleep(2);  // 每10秒读取一次
    //     }
    // });
    // dpLanesShowThread.detach();

    // std::cout << "设备测试程序启中..." << std::endl;

    // signal(SIGINT, signalHandler);
    // signal(SIGTERM, signalHandler);
                   
    // Uart uart("/dev/ttyS3");               // TODO : 串口设备需要根据板卡信息进行修改，固件未做适配，暂时写死，testapp无法适配各个板卡。
    // ProtocolParser protocol(uart);
    // TaskQueue taskQueue;
    // TaskQueue gpioTaskQueue;
    // TaskHandler taskHandler(protocol);

    // if (!uart.open()) {
    //     std::cerr << "无法打开串口，程序退出" << std::endl;
    //     return 1;
    // }

    // if (!uart.configure(115200, 8, 'N', 1)) {
    //     std::cerr << "无法配置串口，程序退出" << std::endl;
    //     uart.close();
    //     return 1;
    // }

    // g_running = true;

    // std::thread receiver(receiveThread, std::ref(uart), std::ref(protocol), std::ref(taskQueue));
    // std::thread processor(taskProcessingThread, std::ref(taskQueue), std::ref(taskHandler), std::ref(Board));

    // std::cout << "设备测试程序启动成功"<< std::endl;

    // receiver.join();
    // processor.join();

    // uart.close();

    // std::cout << "程序已退出" << std::endl;
    return 0;
}
