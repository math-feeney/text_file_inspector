#ifndef LINUX_H
#define LINUX_H

#include "header.h"
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>


int InitFile(const char *path, file_info *file_info_in);

#endif

