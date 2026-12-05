/* @unit RenderQueue */
/* 8c02239c */
#include <shinobi.h>
#include "includes.h" /* NM_STATIC */
#include "022464_render.h"
#include "02239c_render_queue.h"

/* ====================
 * Functions
 * ====================
 */

void RenderQueueReset_8c02239c(void)
{
    int i;

    for (i = 0; i < RENDER_LAYER_COUNT; i++) {
        var_drawCommandCount_8c226570[i] = 0;
    }
}

/* Queues a draw-object command (types 0-4). Nothing calls it. */
NM_STATIC void queueObjectDraw_8c0223b2(RenderLayer layer, DrawCommandType type, NJS_MATRIX *matrix, NJS_TEXLIST *texlist, NJS_OBJECT *object)
{
    DrawCommand *cmd;

    if (var_drawCommandCount_8c226570[layer] >= 0x80) {
        return;
    }

    cmd = var_drawCommands_8c22657c[layer]
        + var_drawCommandCount_8c226570[layer];
    cmd->type = type;
    cmd->u.draw.matrix = matrix;
    cmd->u.draw.texlist = texlist;
    cmd->u.draw.obj.object = object;
    var_drawCommandCount_8c226570[layer]++;
}

void RenderQueueDraw_8c0223ea(RenderLayer layer, DrawFn fn, int arg0)
{
    DrawCommand *cmd;

    if (var_drawCommandCount_8c226570[layer] >= 0x80) {
        return;
    }

    cmd = var_drawCommands_8c22657c[layer]
        + var_drawCommandCount_8c226570[layer];
    cmd->type = DRAW_CMD_CALL;
    cmd->u.call.fn = fn;
    cmd->u.call.arg0 = arg0;
    var_drawCommandCount_8c226570[layer]++;
}

void RenderQueueDraw2_8c022420(RenderLayer layer, DrawFn2 fn, int arg0, int arg1)
{
    DrawCommand *cmd;

    if (var_drawCommandCount_8c226570[layer] >= 0x80) {
        return;
    }

    cmd = var_drawCommands_8c22657c[layer]
        + var_drawCommandCount_8c226570[layer];
    cmd->type = DRAW_CMD_CALL2;
    cmd->u.call2.fn = fn;
    cmd->u.call2.arg0 = arg0;
    cmd->u.call2.arg1 = arg1;
    var_drawCommandCount_8c226570[layer]++;
}

#ifdef NAOMI_ADD_DRAW_CMD_CALL_ALT
void RenderQueueDrawAlt_8c038ff0(RenderLayer layer, DrawFn fn, int arg0)
{
    DrawCommand *cmd;

    if (var_drawCommandCount_8c226570[layer] >= 0x80) {
        return;
    }

    cmd = var_drawCommands_8c22657c[layer]
        + var_drawCommandCount_8c226570[layer];
    cmd->type = DRAW_CMD_CALL_ALT;
    cmd->u.call.fn = fn;
    cmd->u.call.arg0 = arg0;
    var_drawCommandCount_8c226570[layer]++;
}
#endif
