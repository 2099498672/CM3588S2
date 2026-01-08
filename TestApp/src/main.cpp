#include <thread>
#include <iostream>
#include <signal.h>
#include <atomic>
#include <csignal>

#include "protocol/ProtocolParser.h"
#include "project/BoardFactory.h"
#include "hardware/RkGenericBoard.h"
#include "task/TaskQueue.h"
#include "task/TaskHandler.h"
#include "util/Timer.h"
#include "util/ZenityDialog.h"
#include "common/Constants.h"
#include "Uart.h"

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
            for (ssize_t i = 0; i < len; ++i) {
                printf("0x%x ", buffer[i]);
            }
            printf("\n");
        } 

        int parseResult = protocol.parseFrame();
        if (parseResult == 1) {
            Task task = protocol.getTask();
            taskQueue.push(task);
            std::cout << "任务入队" << std::endl;
        }             
    }
}

void taskProcessingThread(TaskQueue& taskQueue, TaskHandler& taskHandler, std::unique_ptr<RkGenericBoard>& Board) {
    while (g_running) {
        Task task = taskQueue.pop();         
        taskHandler.processTask(task, Board);
    }
}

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

    std::cout << "设备测试程序启中..." << std::endl;

    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
                   
    Uart uart("/dev/ttyS0");               // TODO : 串口设备需要根据板卡信息进行修改，固件未做适配，暂时写死，testapp无法适配各个板卡。
    ProtocolParser protocol(uart);
    TaskQueue taskQueue;
    TaskQueue gpioTaskQueue;
    TaskHandler taskHandler(protocol);

    if (!uart.open()) {
        std::cerr << "无法打开串口，程序退出" << std::endl;
        return 1;
    }

    if (!uart.configure(115200, 8, 'N', 1)) {
        std::cerr << "无法配置串口，程序退出" << std::endl;
        uart.close();
        return 1;
    }

    g_running = true;

    std::thread receiver(receiveThread, std::ref(uart), std::ref(protocol), std::ref(taskQueue));
    std::thread processor(taskProcessingThread, std::ref(taskQueue), std::ref(taskHandler), std::ref(Board));

    std::cout << "设备测试程序启动成功"<< std::endl;

    receiver.join();
    processor.join();

    uart.close();

    std::cout << "程序已退出" << std::endl;
    return 0;
}
