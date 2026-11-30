/* libkernl.a(filestub.o): new_iob (0x001D2A20..0x001D2A90). */

#define DI()                                                                   \
    do {                                                                       \
        unsigned int _st;                                                      \
        do {                                                                   \
            __asm__ __volatile__("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(_st));  \
        } while (_st & 0x10000);                                               \
    } while (0)

#define EI() __asm__ __volatile__("ei")

typedef struct {
    int fd;
    int flag;
    int pad[2];
} SceIob;

extern SceIob D_01B76050[16];

void *new_iob(void)
{
    SceIob *p;
    SceIob *end;

    DI();
    p = D_01B76050;
    end = (SceIob *)((char *)p + 0x100);
    while (p < end) {
        if (p->flag == 0) {
            p->flag = 0x10000000;
            EI();
            return p;
        }
        p++;
    }
    EI();
    return 0;
}
