/* 8c0281ac */
#ifndef _0281AC_SIGNAL_DRAW_H
#define _0281AC_SIGNAL_DRAW_H

/* DrawFn2: objArg is a type-1 TrafficSignal*, matrixArg an NJS_MATRIX*. */
void SignalDrawHead_8c0281ac(int objArg, int matrixArg);

/* DrawFn2 for a type 2/3/4 TrafficSignal's attachment, whose only lamp
 * drawA_0xc8 shows. */
void SignalDrawAttachment_8c028206(int objArg, int matrixArg);

#endif // _0281AC_SIGNAL_DRAW_H
