#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    int mainWindowWidth;
    int mainWindowHeight;
    int mainWindowFullscreen;
    int mainWindowBorderless;
    char mainWindowTitle[256];
} appConfig;

int load_config(const char* filename, appConfig* config);

#endif