#include "hardware/Audio.h"

Audio::Audio(const char* audioEventName):AUDIO_EVENT_NAME(audioEventName) {
}

// 错误处理函数
void Audio::check_error(int err, const char *operation) {
    if (err < 0) {
        fprintf(stderr, "%s error: %s\n", operation, snd_strerror(err));
        exit(EXIT_FAILURE);
    }
}

// 生成简单的正弦波音频（440Hz，即A4音符）
void Audio::generate_tone(short *buffer, int frames) {
    for (int i = 0; i < frames * CHANNELS; i += CHANNELS) {
        double sample = 0.5 * sin(2.0 * M_PI * 440.0 * i / (SAMPLE_RATE * CHANNELS));
        short value = (short)(sample * 32767);
        
        // 双声道
        buffer[i] = value;
        if (i + 1 < frames * CHANNELS) {
            buffer[i + 1] = value;
        }
    }
}

// 播放音频函数
void Audio::play_audio(const char *device, short *buffer, snd_pcm_uframes_t frames) {
    snd_pcm_t *handle;
    int err;
    
    // 打开PCM设备用于播放
    err = snd_pcm_open(&handle, device, SND_PCM_STREAM_PLAYBACK, 0);
    check_error(err, "Playback open");
    
    // 设置硬件参数
    snd_pcm_hw_params_t *params;
    snd_pcm_hw_params_alloca(&params);
    snd_pcm_hw_params_any(handle, params);
    
    snd_pcm_hw_params_set_access(handle, params, SND_PCM_ACCESS_RW_INTERLEAVED);
    snd_pcm_hw_params_set_format(handle, params, FORMAT);
    snd_pcm_hw_params_set_channels(handle, params, CHANNELS);
    unsigned int sample_rate = SAMPLE_RATE;
    snd_pcm_hw_params_set_rate_near(handle, params, &sample_rate, 0);
    
    err = snd_pcm_hw_params(handle, params);
    check_error(err, "Playback set params");
    
    printf("Playing audio...\n");
    
    snd_pcm_uframes_t offset = 0;
    while (offset < frames) {
        snd_pcm_uframes_t frames_to_write = BUFFER_SIZE / CHANNELS;
        if (offset + frames_to_write > frames) {
            frames_to_write = frames - offset;
        }
        
        int err = snd_pcm_writei(handle, buffer + offset * CHANNELS, frames_to_write);
        if (err == -EPIPE) {
            // underrun occurred
            snd_pcm_prepare(handle);
        } else if (err < 0) {
            fprintf(stderr, "Playback write error: %s\n", snd_strerror(err));
        } else {
            offset += err;
        }
    }
    
    // 等待所有数据播放完成
    snd_pcm_drain(handle);
    printf("Playback finished.\n");
    
    // 关闭设备
    snd_pcm_close(handle);
}


void Audio::play_audio(int time) {
    // 固定使用ES8388声卡设备
    /*aplay -D plughw:rockchipes8388 /sample.wav */
    const char *device = "plughw:rockchipes8388"; // 使用ES8388声卡设备名称
    
    // 生成并播放预定义的音频（440Hz正弦波）
    printf("Generating and playing a tone...\n");
    int tone_frames = SAMPLE_RATE * time; // 3秒的音频
    short *tone_buffer = (short *)malloc(tone_frames * CHANNELS * sizeof(short));
    generate_tone(tone_buffer, tone_frames);
    play_audio(device, tone_buffer, tone_frames);
    free(tone_buffer);
}

bool Audio::findEventDevice() {
    DIR *dir;
    struct dirent *entry;
    int fd = -1;
    char device_name[256] = "Unknown";
    dir = opendir(DEV_INPUT);
    if (!dir) {
        perror("无法打开 /dev/input 目录");
        return false;
    }

    while ((entry = readdir(dir)) != NULL) {
        // 检查是否为 event 设备
        if (strncmp(entry->d_name, EVENT_DEV, strlen(EVENT_DEV)) == 0) {
            // 构建完整设备路径
            memset(dev_path, 0, sizeof(dev_path));
            snprintf(dev_path, sizeof(dev_path), "%s/%s", DEV_INPUT, entry->d_name);
            
            // 打开设备文件
            fd = open(dev_path, O_RDONLY);
            if (fd == -1) {
                perror("无法打开设备文件");
                continue;
            }

            // 获取设备名称
            if (ioctl(fd, EVIOCGNAME(sizeof(device_name)), device_name) < 0) {
                perror("无法获取设备名称");
                close(fd);
                continue;
            }

            printf("检查设备: %s -> %s\n", dev_path, device_name);

            // 检查是否为目标设备
            if (strstr(device_name, AUDIO_EVENT_NAME) != NULL) {
                printf("找到目标设备: %s (%s)\n", dev_path, device_name);
                closedir(dir);
                close(fd);
                std::cout << "使用设备: " << dev_path << std::endl;
                return true;
            }

            // 不是目标设备，关闭并继续查找
            close(fd);
            fd = -1;
        }
    }

    if (strstr(device_name, AUDIO_EVENT_NAME) == NULL) {
        printf("未找到目标设备: %s\n", AUDIO_EVENT_NAME);
        closedir(dir);
        return false;
    }
}

void Audio::selectAudioIn() {
    int audioFd = open(dev_path, O_RDONLY);
    if (audioFd < 0) {
        LogError(AUDIO_TAG, "Failed to open audio input device: %s", dev_path);
        return;
    }

    struct input_event ev; 

    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(audioFd, &readfds);

    struct timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;

    std::cout << "等待音频输入设备事件..." << std::endl;
    int ret = select(audioFd + 1, &readfds, NULL, NULL, NULL);
    if (ret == -1) {
        perror("select错误");
        close(audioFd);
        return;
    } 
    else if (ret == 0) {
        // 超时
        printf("超时，%d秒内没有音频测试项,插入事件\n", 0);
        close(audioFd);
        return;
    }

    ssize_t n = read(audioFd, &ev, sizeof(ev));
    if (n == -1) {
        perror("读取事件失败");
        close(audioFd);
        return;
    }
    std::cout << "ev.type = " << ev.type << ", ev.code = " << ev.code << ", ev.value = " << ev.value << std::endl;

    // play_audio(10); // 播放3秒音频
    if (/*ev.type && ev.code && */ev.value == 1) {
        // std::cout << "检测到音频输入设备插入" << std::endl;
        LogInfo(AUDIO_TAG, "检测到音频输入设备插入");
        play_audio(5); // 播放3秒音频
    }

    close(audioFd);
}