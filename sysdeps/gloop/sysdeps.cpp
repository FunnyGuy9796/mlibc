#include "mlibc/tcb.hpp"
#include <abi-bits/errno.h>
#include <abi-bits/ioctls.h>
#include <bits/ensure.h>
#include <mlibc/all-sysdeps.hpp>
#include <string.h>
#include <dirent.h>
#include "../../../../../../src/userspace/syscall_nums.h"
#include "../../../../../../src/fs/kstat.h"
#include "../../../../../../src/fs/kdirent.h"

// ANCHOR: stub
#define STUB()                                                                                     \
	({                                                                                             \
		__ensure(!"STUB function was called");                                                     \
		__builtin_unreachable();                                                                   \
	})
// ANCHOR_END: stub

static long syscall1(long n, long a1) {
    long ret;

    __asm__ volatile ("syscall"
        : "=a"(ret), "+D"(a1)
        : "a"(n)
        : "rcx", "rdx", "r8", "r9", "r10", "r11", "rsi", "memory");

    return ret;
}

static long syscall2(long n, long a1, long a2) {
    long ret;

    __asm__ volatile ("syscall"
        : "=a"(ret), "+D"(a1), "+S"(a2)
        : "a"(n)
        : "rcx", "rdx", "r8", "r9", "r10", "r11", "memory");

    return ret;
}

static long syscall3(long n, long a1, long a2, long a3) {
    long ret;

    __asm__ volatile ("syscall"
        : "=a"(ret), "+D"(a1), "+S"(a2), "+d"(a3)
        : "a"(n)
        : "rcx", "r8", "r9", "r10", "r11", "memory");

    return ret;
}

static long syscall4(long n, long a1, long a2, long a3, long a4) {
    long ret;
    register long r10 __asm__("r10") = a4;

    __asm__ volatile ("syscall"
        : "=a"(ret), "+D"(a1), "+S"(a2), "+d"(a3), "+r"(r10)
        : "a"(n)
        : "rcx", "r8", "r9", "r11", "memory");

    return ret;
}

static long syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6) {
    long ret;
    register long r10 __asm__("r10") = a4;
    register long r8  __asm__("r8")  = a5;
    register long r9  __asm__("r9")  = a6;

    __asm__ volatile ("syscall"
        : "=a"(ret), "+D"(a1), "+S"(a2), "+d"(a3), "+r"(r10), "+r"(r8), "+r"(r9)
        : "a"(n)
        : "rcx", "r11", "memory");

    return ret;
}

namespace mlibc {

void Sysdeps<LibcPanic>::operator()() {
	sysdep<LibcLog>("!!! mlibc panic !!!");
	sysdep<Exit>(-1);

	__builtin_trap();
}

void Sysdeps<LibcLog>::operator()(const char *msg) {
	ssize_t unused;

	sysdep<Write>(2, msg, strlen(msg), &unused);
}

int Sysdeps<Tcgetattr>::operator()(int fd, struct termios *attr) {
    return sysdep<Ioctl>(fd, TCGETS, attr, nullptr);
}

int Sysdeps<Tcsetattr>::operator()(int fd, int action, const struct termios *attr) {
    unsigned long req;
    switch (action) {
        case TCSANOW: {
			req = TCSETS;
			
			break;
		}

        case TCSADRAIN: {
			req = TCSETSW;
			
			break;
		}
        
		case TCSAFLUSH: {
			req = TCSETSF;
			
			break;
		}
        
		default:
			return EINVAL;
    }
	
    return sysdep<Ioctl>(fd, req, (void *)attr, nullptr);
}

int Sysdeps<Isatty>::operator()(int fd) {
	struct termios t;

    return sysdep<Tcgetattr>(fd, &t);
}

int Sysdeps<Write>::operator()(int fd, const void *buf, size_t count, ssize_t *bytes_written) {
	long r = syscall3(SYS_WRITE, fd, (long)buf, count);

	if (r < 0)
		return -r;

	*bytes_written = r;

	return 0;
}

int Sysdeps<TcbSet>::operator()(void *pointer) {
	long r = syscall3(SYS_SET_FS_BASE, (long)pointer, 0, 0);
	
	return r < 0 ? -r : 0;
}

int Sysdeps<AnonAllocate>::operator()(size_t size, void **pointer) {
	return sysdep<VmMap>(nullptr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0, pointer);
}

int Sysdeps<AnonFree>::operator()(void *pointer, size_t size) {
	return sysdep<VmUnmap>(pointer, size);
}

int Sysdeps<Seek>::operator()(int fd, off_t offset, int whence, off_t *new_offset) {
	long r = syscall3(SYS_SEEK, fd, offset, whence);

	if (r < 0)
		return -r;

	*new_offset = r;

	return 0;
}

void Sysdeps<Exit>::operator()(int status) {
	syscall1(SYS_EXIT, status);

	__builtin_unreachable();
}

// ANCHOR: stubbed-sysdep
int Sysdeps<Close>::operator()(int fd) {
	long r = syscall1(SYS_CLOSE, fd);

	return r < 0 ? -r : 0;
}
// ANCHOR_END: stubbed-sysdep

int Sysdeps<FutexWake>::operator()(int *, bool) {
	STUB();
}

int Sysdeps<FutexWait>::operator()(int *, int, timespec const *) {
	syscall1(SYS_SLEEP, 1);
}

int Sysdeps<Read>::operator()(int fd, void *buf, size_t count, ssize_t *bytes_read) {
	long r = syscall3(SYS_READ, fd, (long)buf, count);

	if (r < 0)
		return -r;

	*bytes_read = r;

	return 0;
}

int Sysdeps<Open>::operator()(const char *path, int flags, unsigned int mode, int *fd) {
	(void)mode;
	long r = syscall3(SYS_OPEN, (long)path, flags, 0);

	if (r < 0)
		return -r;

	*fd = r;

	return 0;
}

int Sysdeps<Stat>::operator()(fsfd_target target, int fd, const char *path, int flags, struct stat *out) {
    struct kstat st;
    long ret;

    if (target == fsfd_target::fd)
        ret = syscall2(SYS_FSTAT, fd, (long)&st);
    else if (target == fsfd_target::path || (target == fsfd_target::fd_path && fd == AT_FDCWD))
        ret = syscall2(SYS_STAT, (long)path, (long)&st);
    else
        return ENOSYS;

    if (ret < 0)
        return -ret;

    memset(out, 0, sizeof(*out));

    out->st_ino = st.ino;
    out->st_size = st.size;
    out->st_nlink = 1;
    out->st_blksize = 4096;
    out->st_blocks = (st.size + 511) / 512;
    out->st_mode = st.type == V_DIR ? S_IFDIR | 0755 : st.type == V_DEV ? S_IFCHR | 0666 : S_IFREG | 0644;

    return 0;
}

int Sysdeps<Ioctl>::operator()(int fd, unsigned long request, void *arg, int *result) {
    long ret = syscall3(SYS_IOCTL, fd, request, (long)arg);
	
    if (ret < 0)
        return -ret;
		
    if (result)
        *result = ret;

    return 0;
}

int Sysdeps<GetCwd>::operator()(char *buf, size_t size) {
	long ret = syscall2(SYS_GETCWD, (long)buf, size);

	return ret < 0 ? -ret : 0;
}

int Sysdeps<Chdir>::operator()(const char *path) {
	long ret = syscall1(SYS_CHDIR, (long)path);

	return ret < 0 ? -ret : 0;
}

int Sysdeps<OpenDir>::operator()(const char *path, int *fd) {
    int e = sysdep<Open>(path, O_RDONLY, 0, fd);

    if (e)
        return e;

    struct kstat st;
    long r = syscall2(SYS_FSTAT, *fd, (long)&st);

    if (r < 0 || st.type != V_DIR) {
        sysdep<Close>(*fd);

        return r < 0 ? -r : ENOTDIR;
    }

    return 0;
}

int Sysdeps<ReadEntries>::operator()(int handle, void *buffer, size_t max_size, size_t *bytes_read) {
    if (max_size < sizeof(struct dirent))
        return EINVAL;

    struct kdirent k;
    long r = syscall2(SYS_READDIR, handle, (long)&k);

    if (r < 0)
        return -r;

    if (r == 0) {
        *bytes_read = 0;
		
        return 0;
    }

    struct dirent *d = (struct dirent *)buffer;

    memset(d, 0, sizeof(*d));

    d->d_ino = k.ino;
    d->d_type = k.type == V_DIR ? DT_DIR : k.type == V_DEV ? DT_CHR : DT_REG;
    d->d_reclen = sizeof(*d);

    strcpy(d->d_name, k.name);

    *bytes_read = d->d_reclen;

    return 0;
}

int Sysdeps<VmMap>::operator()(void *hint, size_t size, int prot, int flags, int fd, off_t offset, void **window) {
	long r = syscall6(SYS_MMAP, (long)hint, size, prot, flags, fd, offset);

	if (r < 0)
		return -r;

	*window = (void *)r;

	return 0;
}

int Sysdeps<VmUnmap>::operator()(void *pointer, size_t size) {
	long r = syscall3(SYS_MUNMAP, (long)pointer, size, 0);

	return r < 0 ? -r : 0;
}

int Sysdeps<ClockGet>::operator()(int clock, time_t *secs, long *nanos) {
	long r = syscall1(SYS_CLOCK_GET, (long)clock);

	if (r < 0)
		return -r;

	*secs = r / 1000000000L;
	*nanos = r % 1000000000L;

	return 0;
}

int Sysdeps<Sleep>::operator()(time_t *secs, long *nanos) {
	long ms = *secs * 1000 + (*nanos + 999999) / 1000000;
	long r = syscall1(SYS_SLEEP, ms);

	if (r < 0)
		return -r;

	*secs = 0;
	*nanos = 0;

	return 0;
}

int Sysdeps<Waitpid>::operator()(pid_t pid, int *status, int flags, struct rusage *, pid_t *ret_pid) {
	int code = 0;
	long r = syscall3(SYS_WAIT, pid, (long)&code, flags);

	if (r < 0)
		return -r;

	if (r > 0 && status)
		*status = (code & 0xff) << 8;

	*ret_pid = r;

	return 0;
}
} // namespace mlibc