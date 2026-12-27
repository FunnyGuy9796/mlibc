#ifndef _ABIBITS_IOCTLS_H
#define _ABIBITS_IOCTLS_H

#define _IOC_NONE 0u
#define _IOC_WRITE 1u
#define _IOC_READ 2u

#define _IOC(dir, type, nr, size) \
    (((dir) << 30) | ((size) << 16) | ((type) << 8) | (nr))
#define _IOR(type, nr, t) _IOC(_IOC_READ, type, nr, sizeof(t))
#define _IOW(type, nr, t) _IOC(_IOC_WRITE, type, nr, sizeof(t))
#define _IOWR(type, nr, t) _IOC(_IOC_READ | _IOC_WRITE, type, nr, sizeof(t))

#define _IOC_DIR(cmd) ((cmd) >> 30)
#define _IOC_SIZE(cmd) (((cmd) >> 16) & 0x3fff)

#define TCGETS 0x5401
#define TCSETS 0x5402
#define TCSETSW 0x5403
#define TCSETSF 0x5404
#define TIOCGWINSZ 0x5413

#define KDSETMODE 0x4b3a

#define KD_TEXT 0x00
#define KD_GRAPHICS 0x01

#endif