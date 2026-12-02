#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <sys/mman.h>
#include <orbis/libkernel.h>
#include <orbis/Pad.h>

#ifndef MAP_ANONYMOUS
#define MAP_ANONYMOUS 0x1000
#endif

#define sys_mmap(addr, len, prot, flags, fd, offset) mmap(addr, len, prot, flags, fd, offset)
#define sys_munmap(addr, len) munmap(addr, len)
#define printfsocket(...)
