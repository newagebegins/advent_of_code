#if !defined(MAIN_H)
#define MAIN_H

#define DEBUG_OUTPUT 0

struct parsed_input
{
    u32 Depth;
    u32 TargetX;
    u32 TargetY;
};

enum region_type
{
    Region_Rocky,
    Region_Wet,
    Region_Narrow,
};

#endif
