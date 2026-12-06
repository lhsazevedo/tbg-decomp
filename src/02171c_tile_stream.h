/* 8c02171c */
#ifndef _02171C_TILE_STREAM_H
#define _02171C_TILE_STREAM_H

#include <shinobi.h>
#include "011120_asset_queues.h" /* LoadedModel */

/* =================
 * Type Declarations
 * =================
 */

/* A layer's .PAC: tileOffsets are from the file base, 0 = no data. */
typedef struct {
    int width;
    int height;
    int tileOffsets[1]; /* width * height */
} TileIndex;

/* A course's *_X.DAT: each tile's model file, "" for none. Only the dims
 * are read. */
typedef struct {
    int width;
    int height;
    float tileSizeX;
    float tileSizeZ;
    char **models; /* width * height */
} TileLayer;

/* Inclusive, in tiles. A list ends at a rect with endCol and endRow both 0. */
typedef struct {
    Sint8 startCol;
    Sint8 startRow;
    Sint8 endCol;
    Sint8 endRow;
} TileRect;

/* =========
 * Functions
 * =========
 */

void TileStreamClearSlots_8c02171c(void);
void TileStreamTeardown_8c021724(void);
void TileStreamInit_8c02175a(void);
void TileStreamLoad_8c021810(void);
void TileStreamRequestUpload_8c02190a(void);
void TileStreamReleaseAll_8c021a24(void);
void TileStreamDrawTile_8c021b34(LoadedModel *slot);

#endif // _02171C_TILE_STREAM_H
