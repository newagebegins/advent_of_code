#if !defined(MAIN_H)
#define MAIN_H

#define DEBUG_OUTPUT 0

struct v2i
{
    s32 X, Y;
};

enum cell_type
{
    Cell_Sand,
    Cell_Clay,
    Cell_WaterPath,
    Cell_WaterRest,
};

struct map
{
    s32 Width;
    s32 Height;
    u8 *Cells;
};

struct parsed_input
{
    map Map;
    s32 SpringX;
};

struct span
{
    b32 IsHorizontal;
    union
    {
        s32 X;
        s32 Y;
    };
    union
    {
        s32 XSpan[2];
        s32 YSpan[2];
    };
};

#endif
