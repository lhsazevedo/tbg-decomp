#include "0289ac_pedestrians.h"

extern int g0[];
extern int g1[];
extern int g2[];
extern int g3[];
extern int g4[];
extern int g5[];
extern int g6[];
extern int g7[];

int *table[] = {
    g0,
    g1,
    g2,
    g3,
    g4,
    g5,
    g6,
    g7,
    0
};

int g0[] = {8, 79, -1};

int g1[] = {8, 10, 14, 16, 81, -1};

int g2[] = {10, 14, 16, 81, -1};

int g3[] = {16, 22, -1};

int g4[] = {22, 26, 84, -1};

int g5[] = {26, 84, 86, -1};

int g6[] = {42, -1};

int g7[] = {-1};
