#ifndef __CM3588_CMD3588V2_H__
#define __CM3588_CMD3588V2_H__

#include "hardware/RkGenericBoard.h"
#include "util/Log.h"

class CM3588_CMD3588V2 : public RkGenericBoard {
public:
    CM3588_CMD3588V2();
    CM3588_CMD3588V2( 
            const char* mmcDeviceSizePath, const char* pcieDeviceSizePath,     /* Storage */
            const char* tfCardDeviceSizePath,   /* Tf */
            // const char* keyEventPath, int keyTimeOut,   /* Key */
            const char* rledPath, LED_CTRL rled_status, const char* gledPath, LED_CTRL gled_status, /* Led */
            const char* hwidPath, /* BaseInfo */
            const char* audioEventName,  /* audio */

            const char* fanCtrlPath, FAN_CTRL initialStatus, 
            const char* interface, int scanCount,
            const std::string& rtcDevicePath);


    bool getFirmwareVersion(std::string& fwVersion) override;
};

#endif