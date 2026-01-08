#ifndef __AUDIO_H__
#define __AUDIO_H__

#include <stdio.h>
#include <stdlib.h>
#include <alsa/asoundlib.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>
#include <sys/select.h>
#include <sys/time.h>
#include <errno.h>
#include <map>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/input.h>
#include <dirent.h>
#include "util/Log.h"

#define DEV_INPUT "/dev/input"
#define EVENT_DEV "event"

#define SAMPLE_RATE 44100
#define CHANNELS 2
#define FORMAT SND_PCM_FORMAT_S16_LE
#define BUFFER_SIZE 1024

class Audio {
private:
    const char* AUDIO_TAG = "AUDIO";
    const char* AUDIO_EVENT_NAME;

    void play_audio(const char *device, short *buffer, snd_pcm_uframes_t frames);
    void generate_tone(short *buffer, int frames);
    void check_error(int err, const char *operation);
    void play_audio(int time);

public:
    
    char dev_path[256] = {0};
    Audio(const char* audioEventName = "rockchip-es8388 Headset");
    bool findEventDevice();
    void selectAudioIn();
private:

};

#endif