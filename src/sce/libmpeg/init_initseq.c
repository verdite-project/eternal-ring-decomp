#include <libmpeg.h>
#include <libmpeg_internal.h>

void func_001DC800(sceMpeg *mp)
{
    MpegSys *r = mp->sys;
    MpegHeap *heap;
    unsigned int size;

    if (_isMpeg2 == 0) {
        _progressive_sequence = 1;
        _chroma_format = 1;
        _progressive_frame = 1;
        _picture_structure = 3;
        _frame_pred_frame_dct = 1;
        _matrix_coefficients = 5;
    }
    _widthMB = (_horizontal_size + 15) >> 4;
    _heightMB = (_isMpeg2 != 0 && _progressive_sequence == 0) ? ((_vertical_size + 31) >> 5) * 2
                                                              : (_vertical_size + 15) >> 4;
    _picWidth = _widthMB * 16;
    _picHeight = _heightMB * 16;
    if (_picWidth != mp->width || _picHeight != mp->height) {
        mp->width = _picWidth;
        mp->height = _picHeight;
        _cWidth = _picWidth >> 1;
        _cHeight = _picHeight >> 1;
        heap = &r->heap;
        size = (unsigned int)(_picWidth * 0x180 * _picHeight) >> 8;
        _alalcFree(heap);
        r->frameBuff[0] = _alalcAlloc(heap, size, 64);
        r->frameBuff[1] = _alalcAlloc(heap, size, 64);
        r->frameBuff[2] = _alalcAlloc(heap, size, 64);
        _initRefImages(_refFrame0, _refFrame1, _refFrame2, _refTop0, _refTop1, _refTop2, _refBot0,
                       _refBot1, _refBot2, r->frameBuff[0], r->frameBuff[1], r->frameBuff[2]);
        _RefImageInit(_refFrame0, _picWidth, _picHeight);
        _RefImageInit(_refFrame1, _picWidth, _picHeight);
        _RefImageInit(_refFrame2, _picWidth, _picHeight);
        _RefImageInit(_refTop0, _picWidth, _picHeight / 2);
        _RefImageInit(_refTop1, _picWidth, _picHeight / 2);
        _RefImageInit(_refTop2, _picWidth, _picHeight / 2);
        _RefImageInit(_refBot0, _picWidth, _picHeight / 2);
        _RefImageInit(_refBot1, _picWidth, _picHeight / 2);
        _RefImageInit(_refBot2, _picWidth, _picHeight / 2);
    }
}
