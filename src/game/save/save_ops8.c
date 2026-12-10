/* Movie playback teardown, idle thread loop, and debug logging. */
#include "common.h"
#include "gfx/movie.h"
#include "save/save_ops.h"
#include "sdk/eekernel.h"
#include "sdk/sifdev.h"
#include "sdk/stdio.h"
#include "game/save.h"

void Movie_StopPlayback(void) {
    MovieDisplay_Delete(&movie_display);
    MovieReadBuf_Delete(movie_work_buffers.read_buf);
    MovieOut_Delete(&movie_out_buffer);
    TerminateThread(D_0035C3C8);
    DeleteThread(D_0035C3C8);
    TerminateThread(D_0035C3CC);
    DeleteThread(D_0035C3CC);
    DisableDmac(2);
    RemoveDmacHandler(2, movie_decoder.dmac_handler);
    DisableIntc(2);
    RemoveIntcHandler(2, movie_decoder.intc_handler);
    MovieVideo_Delete(&movie_decoder);
    MovieAudio_Delete(&movie_audio);
    sceClose(movie_file_fd);
}

void Movie_IdleThread(void) {
    while (1) {
        Movie_Yield();
    }
}

void Movie_DebugPrint(char *message) {
    printf(D_00356978, message);
}
