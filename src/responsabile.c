#include "../include/common.h"
#include "../include/config_reader.h"
#include "../include/ipc.h"
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static Config g_cfg;
static Menu g_menu;
static pid_t *child_pids;
static int n_children;