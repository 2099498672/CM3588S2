#include "hardware/Fan.h"

Fan::Fan(const char* ctrlPath, FAN_CTRL initialStatus) 
    : FAN_CTRL_PATH(ctrlPath), fanStatus(FAN_OFF), fanFd(-1) {
    fanFd = open(FAN_CTRL_PATH, O_WRONLY);
    if (fanFd < 0) {
        LogError(FAN_TAG, "Failed to open fan control file: %s", FAN_CTRL_PATH);
        fanFd = -1;
    }
    
    if (!fanCtrl(initialStatus)) {
        LogError(FAN_TAG, "Failed to initialize fan control");
        close(fanFd);
        fanFd = -1;
    }
}

Fan::~Fan() {
    if (fanFd >= 0) {
        close(fanFd);
    }
}

bool Fan::fanCtrl(FAN_CTRL status) {
    if (fanFd < 0) {
        LogError(FAN_TAG, "Fan control file not opened");
        return false;
    }


    if (status != FAN_OFF && status != FAN_ON) {
        LogError(FAN_TAG, "Invalid fan status");
        return false;
    }

    const char* value = (status == FAN_ON) ? "on" : "off";
    ssize_t len = (status == FAN_ON) ? 2 : 3;
    
    ssize_t written = write(fanFd, value, len);
    if (written != len) {
        LogError(FAN_TAG, "Failed to write to fan control file");
        return false;
    }
    
    fanStatus = status;
    LogDebug(FAN_TAG, "Fan status set to: %s", (status == FAN_ON) ? "ON" : "OFF");
    return true;
}
