/* 8c02239c */
#ifndef _02239C_RENDER_QUEUE_H
#define _02239C_RENDER_QUEUE_H

#include <njdef.h>
#include "version.h"

/* =================
 * Type Declarations
 * =================
 */

/* Draw-command queues; RenderDrawFrame_8c022560 draws each with its own camera. */
typedef enum {
    RENDER_LAYER_MAIN   = 0,
    RENDER_LAYER_MIRROR = 1,
    RENDER_LAYER_CABIN  = 2,
    RENDER_LAYER_COUNT
} RenderLayer;

typedef void (*DrawFn)(int);
typedef void (*DrawFn2)(int, int);

/* Any other value is a no-op entry. */
typedef enum {
    /* Nothing in the game queues 0-4, only the callback entries 5-6. */
    DRAW_CMD_DRAW_OBJECT            = 0,
    DRAW_CMD_CNK_DRAW_OBJECT        = 1,
    DRAW_CMD_CNK_EASY_DRAW_OBJECT   = 2,
    DRAW_CMD_CNK_SIMPLE_DRAW_OBJECT = 3,
    DRAW_CMD_CNK_MOD_DRAW_OBJECT    = 4,
    DRAW_CMD_CALL                   = 5,
    DRAW_CMD_CALL2                  = 6,
#ifdef NAOMI_ADD_DRAW_CMD_CALL_ALT
    /* Drawn as DRAW_CMD_CALL. */
    DRAW_CMD_CALL_ALT               = 7
#endif
} DrawCommandType;

typedef struct {
    DrawCommandType type;
    union {
        /* 0-4; type 4 skips njSetTexture */
        struct {
            NJS_MATRIX *matrix;
            NJS_TEXLIST *texlist;
            union {
                NJS_OBJECT *object;        /* type 0 */
                NJS_CNK_OBJECT *cnkObject; /* types 1-4 */
            } obj;
        } draw;
        /* 5, 7 */
        struct {
            DrawFn fn;
            int arg0;
        } call;
        /* 6 */
        struct {
            DrawFn2 fn;
            int arg0;
            int arg1;
        } call2;
    } u;
} DrawCommand;

/* =========
 * Functions
 * =========
 */

void RenderQueueReset_8c02239c(void);
void RenderQueueDraw_8c0223ea(RenderLayer layer, DrawFn fn, int arg0);
void RenderQueueDraw2_8c022420(RenderLayer layer, DrawFn2 fn, int arg0, int arg1);
#ifdef NAOMI_ADD_DRAW_CMD_CALL_ALT
void RenderQueueDrawAlt_8c038ff0(RenderLayer layer, DrawFn fn, int arg0);
#endif

#endif // _02239C_RENDER_QUEUE_H
