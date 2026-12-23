#ifndef _SYS_GLOOP_H
#define _SYS_GLOOP_H

#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

pid_t spawn(const char *path, char *const argv[], char *const envp[]);

#ifdef __cplusplus
}
#endif

#endif