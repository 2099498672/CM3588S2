#include "project/BoardFactory.h"
#include "project/CM3588S2/CM3588S2.h"
#include "project/CM3588_CMD3588V2/CM3588_CMD3588V2.h"

std::unique_ptr<RkGenericBoard> BoardFactory::create_board(const std::string& board_name) {
    if (board_name == "CM3588S2") {
        std::cout << "Creating CM3588S2 board instance" << std::endl;
        return std::make_unique<CM3588S2>();
    } else if (board_name == "CM3588_CMD3588V2"){
        std::cerr << "Creating CM3588S2 board instance" << board_name << std::endl;
        return std::make_unique<CM3588_CMD3588V2>(
            "/sys/class/block/mmcblk0/size", "/sys/class/block/nvme0n1/size",      /* Storage : emmc path, pcie path*/
            "/sys/class/block/mmcblk1/size",   /* Tf : tf card path */
            "/sys/class/leds/led_red/brightness", LED_OFF, "/sys/class/leds/led_green/brightness", LED_OFF, /* Led : rled path, rled status, gled path, gled status */
            "/proc/device-tree/hw-board/hw-version", /* BaseInfo : hwid path */
            "rockchip-es8388 Headset",  /* audio : audio event name */

            "/sys/devices/platform/fan_ctrl.0/fan_ctrl", FAN_OFF, /* Fan : fan ctrl path, initial status */
            "wlan0", 5, /* Wifi : interface, scan count */
            "/dev/rtc0" /* Rtc : rtc device path */
        );
    } else {
        std::cerr << "Unknown board type: " << board_name << std::endl;
        return nullptr;
    }
}