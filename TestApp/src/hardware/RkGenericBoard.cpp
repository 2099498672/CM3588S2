#include "hardware/RkGenericBoard.h"

RkGenericBoard::RkGenericBoard() {
    LogInfo("RkGenericBoard", "RkGenericBoard initialized");
}

RkGenericBoard::RkGenericBoard(
                                const char* mmcDeviceSizePath, const char* pcieDeviceSizePath,  /* Storage */
                                const char* tfCardDeviceSizePath, /* Tf */
                                // const char* keyEventPath, int keyTimeOut,   /* Key */
                                const char* rledPath, LED_CTRL rled_status, const char* gledPath, LED_CTRL gled_status, /* Led */
                                const char* hwidPath,                          /* BaseInfo */
                                const char* audioEventName,  /* audio */

                                const char* fanCtrlPath, FAN_CTRL initialStatus, 
                                const char* interface, int scanCount,
                                const std::string& rtcDevicePath)
    : 
      Storage(mmcDeviceSizePath, pcieDeviceSizePath),
      Tf(tfCardDeviceSizePath),
      // Key(keyEventPath, keyTimeOut),
      Led(rledPath, rled_status, gledPath, gled_status),
      BaseInfo(hwidPath),
      Audio(audioEventName),

      Fan(fanCtrlPath, initialStatus),
      Wifi(interface, scanCount),
      Rtc(rtcDevicePath) {


    LogInfo("RkGenericBoard", "RkGenericBoard with Fan initialized");
    LogInfo("RkGenericBoard", "CM3588_CMD3588V2 with Fan initialized");
    LogInfo("RkGenericBoard", "mmcDeviceSizePath: %s", mmcDeviceSizePath);
    LogInfo("RkGenericBoard", "pcieDeviceSizePath: %s", pcieDeviceSizePath);
    LogInfo("RkGenericBoard", "tfCardDeviceSizePath: %s", tfCardDeviceSizePath);
    LogInfo("RkGenericBoard", "rledPath: %s, rled_status: %d", rledPath, rled_status);
    LogInfo("RkGenericBoard", "gledPath: %s, gled_status: %d", gledPath, gled_status);
    LogInfo("RkGenericBoard", "hwidPath: %s", hwidPath);
    LogInfo("RkGenericBoard", "audioEventName: %s", audioEventName);
    LogInfo("RkGenericBoard", "fanCtrlPath: %s", fanCtrlPath);
    LogInfo("RkGenericBoard", "interface: %s, scanCount: %d", interface, scanCount);
    LogInfo("RkGenericBoard", "rtcDevicePath: %s", rtcDevicePath.c_str());
}