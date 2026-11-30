/* The period toolchain (ee-gcc 2.9-991111's driver, cpp/cc1 and ee-as, and
 * SCE's 2.10 assembler) is 32-bit Linux code that takes obstack from the
 * host's libc and uses non-LFS 32-bit stat/fstat calls.  Asked for a
 * default-sized chunk (size 0), glibc of the time gave 4096 minus malloc's
 * overhead rounded to 8 bytes, 4072; glibc since 2.28 rounds to 16 and gives
 * 4064.  ee-as's R5900 short-loop padding counts to the end of an
 * obstack-backed frag, so the chunk size decides where its padding nops land.
 * On WSL2 DrvFs/9p, 64-bit Windows/NTFS inodes overflow 32-bit struct stat
 * with EOVERFLOW; the __xstat/__fxstat/__lxstat wrappers below delegate to the
 * 64-bit libc entrypoints and fold st_ino into 32 bits. */
#define _GNU_SOURCE
#define _LARGEFILE64_SOURCE
#include <stddef.h>
#include <stdint.h>
#include <sys/stat.h>

extern void *dlsym(void *, const char *);
#define RTLD_NEXT ((void *)-1l)

typedef int (*obstack_begin_fn)(void *, size_t, size_t, void *, void *);
typedef int (*xstat64_fn)(int, const char *, struct stat64 *);
typedef int (*fxstat64_fn)(int, int, struct stat64 *);

int _obstack_begin(void *h, size_t size, size_t alignment, void *chunkfun, void *freefun)
{
    static obstack_begin_fn next;

    if (next == 0)
        next = (obstack_begin_fn)dlsym(RTLD_NEXT, "_obstack_begin");
    if (size == 0)
        size = 4072;
    return next(h, size, alignment, chunkfun, freefun);
}

static void copy_stat64_to_stat(struct stat *dst, const struct stat64 *src)
{
    volatile unsigned char *p = (volatile unsigned char *)dst;
    size_t i;
    uint64_t ino64;
    uint32_t ino32;

    for (i = 0; i < sizeof(*dst); i++)
        p[i] = 0;

    ino64 = (uint64_t)src->st_ino;
    ino32 = (uint32_t)(ino64 ^ (ino64 >> 32));
    if (ino32 == 0 && ino64 != 0)
        ino32 = 1;

    dst->st_dev = src->st_dev;
    dst->st_ino = (ino_t)ino32;
    dst->st_mode = src->st_mode;
    dst->st_nlink = src->st_nlink;
    dst->st_uid = src->st_uid;
    dst->st_gid = src->st_gid;
    dst->st_rdev = src->st_rdev;
    dst->st_size = (off_t)src->st_size;
    dst->st_blksize = src->st_blksize;
    dst->st_blocks = (blkcnt_t)src->st_blocks;
    dst->st_atim = src->st_atim;
    dst->st_mtim = src->st_mtim;
    dst->st_ctim = src->st_ctim;
}

int __xstat(int ver, const char *path, struct stat *buf)
{
    static xstat64_fn next;
    struct stat64 st64;
    int rc;

    if (next == 0)
        next = (xstat64_fn)dlsym(RTLD_NEXT, "__xstat64");
    rc = next(ver, path, &st64);
    if (rc == 0)
        copy_stat64_to_stat(buf, &st64);
    return rc;
}

int __fxstat(int ver, int fd, struct stat *buf)
{
    static fxstat64_fn next;
    struct stat64 st64;
    int rc;

    if (next == 0)
        next = (fxstat64_fn)dlsym(RTLD_NEXT, "__fxstat64");
    rc = next(ver, fd, &st64);
    if (rc == 0)
        copy_stat64_to_stat(buf, &st64);
    return rc;
}

int __lxstat(int ver, const char *path, struct stat *buf)
{
    static xstat64_fn next;
    struct stat64 st64;
    int rc;

    if (next == 0)
        next = (xstat64_fn)dlsym(RTLD_NEXT, "__lxstat64");
    rc = next(ver, path, &st64);
    if (rc == 0)
        copy_stat64_to_stat(buf, &st64);
    return rc;
}
