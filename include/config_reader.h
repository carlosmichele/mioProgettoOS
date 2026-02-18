#ifndef CONFIG_READER_H
#define CONFIG_READER_H

#include "common.h"

int read_config(const char *path, Config *cfg);
int load_config(Config *cfg);
int load_menu(const char *path, Menu *menu);

#endif
