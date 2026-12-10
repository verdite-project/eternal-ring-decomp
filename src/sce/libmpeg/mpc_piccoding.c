#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

void _pictureCodingExtension(void) {
    MpegSys *p = _theSceMpeg->sys;
    unsigned int v;

    _f_code[0][0] = _nextBit(4);
    _f_code[0][1] = _nextBit(4);
    _f_code[1][0] = _nextBit(4);
    _f_code[1][1] = _nextBit(4);
    _intra_dc_precision = _nextBit(2);
    *IPU_CTRL = (*IPU_CTRL & ~0x30000U) | (_intra_dc_precision << 16);
    _picture_structure = _nextBit(2);
    if (p->picStructure == 0) {
        p->picStructure = _picture_structure;
    }

    _top_field_first = _nextBit(1);
    _frame_pred_frame_dct = _nextBit(1);
    _concealment_motion_vectors = _nextBit(1);
    _q_scale_type = _nextBit(1);
    *IPU_CTRL = (*IPU_CTRL & ~0x400000U) | (_q_scale_type << 22);
    _intra_vlc_format = _nextBit(1);
    *IPU_CTRL = (*IPU_CTRL & ~0x200000U) | (_intra_vlc_format << 21);
    _alternate_scan = _nextBit(1);
    *IPU_CTRL = (*IPU_CTRL & ~0x100000U) | (_alternate_scan << 20);
    _repeat_first_field = _nextBit(1);
    _chroma_420_type = _nextBit(1);
    _progressive_frame = _nextBit(1);
    _composite_display_flag = _nextBit(1);
    if (_composite_display_flag != 0) {
        _v_axis = _nextBit(1);
        _field_sequence = _nextBit(3);
        _sub_carrier = _nextBit(1);
        _burst_amplitude = _nextBit(7);
        _sub_carrier_phase = _nextBit(8);
    }
}
