#include <errno.h>
#include <sys/gloop.h>
#include "../../../../src/userspace/syscall_nums.h"

pid_t spawn(const char *path, char *const argv[], char *const envp[]) {
	long ret;
	long a1 = (long)path, a2 = (long)argv, a3 = (long)envp;
	__asm__ volatile ("syscall"
		: "=a"(ret), "+D"(a1), "+S"(a2), "+d"(a3)
		: "a"((long)SYS_SPAWN)
		: "rcx", "r8", "r9", "r10", "r11", "memory");
	if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return ret;
}