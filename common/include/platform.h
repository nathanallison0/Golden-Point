#ifndef _GPOINT_PLATFORM_H_
#define _GPOINT_PLATFORM_H_

#ifdef _WIN32
#define PLATFORM_WINDOWS 1
#else
#ifdef __APPLE__
#define PLATFORM_MAC 1
#else
#define PLATFORM_UNIX 1
#endif
#endif

#endif