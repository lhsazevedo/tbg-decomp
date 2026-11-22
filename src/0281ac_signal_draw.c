/* @unit SignalDraw */

#include <shinobi.h>

#include "028258_signal.h" /* TrafficSignal */
#include "0281ac_signal_draw.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Every node this unit switches is authored with the same eval flags, so
 * showing and hiding one only moves NJD_EVAL_HIDE. */
#define EVAL_SHOWN  (NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL | \
                     NJD_EVAL_BREAK | NJD_EVAL_ZXY_ANG)
#define EVAL_HIDDEN (EVAL_SHOWN | NJD_EVAL_HIDE)

/* ====================
 * Functions
 * ====================
 */

void SignalDrawHead_8c0281ac(int objArg, int matrixArg)
{
    TrafficSignal *obj = (TrafficSignal *)objArg;
    NJS_MATRIX *matrix = (NJS_MATRIX *)matrixArg;

    switch (obj->frame_0x0c) {
    case 1:
        obj->lamps_0x10[0]->evalflags = EVAL_SHOWN;
        obj->lamps_0x10[1]->evalflags = EVAL_HIDDEN;
        obj->lamps_0x10[2]->evalflags = EVAL_HIDDEN;
        break;
    case 2:
        obj->lamps_0x10[0]->evalflags = EVAL_HIDDEN;
        obj->lamps_0x10[1]->evalflags = EVAL_SHOWN;
        obj->lamps_0x10[2]->evalflags = EVAL_HIDDEN;
        break;
    case 0:
        obj->lamps_0x10[0]->evalflags = EVAL_HIDDEN;
        obj->lamps_0x10[1]->evalflags = EVAL_HIDDEN;
        obj->lamps_0x10[2]->evalflags = EVAL_SHOWN;
        break;
    }

    njMultiMatrix(0, matrix);
    njSetTexture(obj->tlist_0xb4);
    njCnkSimpleDrawObject((NJS_CNK_OBJECT *)obj->model_0xb8);
}

void SignalDrawAttachment_8c028206(int objArg, int matrixArg)
{
    TrafficSignal *obj = (TrafficSignal *)objArg;
    NJS_MATRIX *matrix = (NJS_MATRIX *)matrixArg;

    if (obj->drawA_0xc8 != 0) {
        obj->lamps_0x10[0]->evalflags &= ~NJD_EVAL_HIDE;
    } else {
        obj->lamps_0x10[0]->evalflags |= NJD_EVAL_HIDE;
    }

    njMultiMatrix(0, matrix);
    njSetTexture(obj->tlist_0xb4);
    njCnkSimpleDrawObject((NJS_CNK_OBJECT *)obj->model_0xb8);
}
