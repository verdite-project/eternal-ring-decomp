/* The libdev.a calls the game makes (core/hw_init.c). */
#ifndef SDK_LIBDEV_H
#define SDK_LIBDEV_H

void sceDevVif0Reset(void); /* definition in sce/ */
void sceDevVif1Reset(void); /* definition in sce/ */
void sceDevVu0Reset(void); /* definition in sce/ */
void sceDevVu1Reset(void); /* definition in sce/ */
#endif
