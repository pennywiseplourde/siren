#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <INIH/ini.h>
#include <ARCH/config.h>

static int config_handler(
    void* user,
    const char* section,
    const char* name,
    const char* value
) {
    appConfig* config = (appConfig*)user;

    if (strcmp(section, "mainWindow") == 0 && strcmp(name, "width") == 0) {
        config->mainWindowWidth = atoi(value);
    }
    else if (strcmp(section, "mainWindow") == 0 && strcmp(name, "height") == 0) {
        config->mainWindowHeight = atoi(value);
    }
    else if (strcmp(section, "mainWindow") == 0 && strcmp(name, "fullscreen") == 0) {
        config->mainWindowFullscreen = atoi(value);
    }
    else if (strcmp(section, "mainWindow") == 0 && strcmp(name, "borderless") == 0) {
        config->mainWindowBorderless = atoi(value);
    }
    else if (strcmp(section, "mainWindow") == 0 && strcmp(name, "title") == 0) {
        strncpy(config->mainWindowTitle, value, sizeof(config->mainWindowTitle));
        config->mainWindowTitle[sizeof(config->mainWindowTitle) - 1] = '\0';
    }

    return 1;
}

int load_config(const char* filename, appConfig* config) {
    config->mainWindowWidth = 800;
    config->mainWindowHeight = 600;
    config->mainWindowBorderless = 0;
    config->mainWindowFullscreen = 0;
    strcpy(config->mainWindowTitle, "config.ini not loaded properly");

    return ini_parse(filename, config_handler, config);
}