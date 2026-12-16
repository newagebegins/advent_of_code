#if !defined(MAIN_H)
#define MAIN_H

struct v3i
{
    s32 x, y, z;
};

struct nanobot
{
    v3i P;
    s32 r;
};

struct nanobots
{
    u32 Count;
    nanobot *Data;
};

struct graph_edge
{
    u32 IndexA;
    u32 IndexB;
};

#endif
