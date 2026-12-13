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

global_variable char RegionChars[] = { '.', '=', '|' };

enum tool
{
    Tool_Neither,
    Tool_Torch,
    Tool_ClimbingGear,
    Tool_Count,
};

struct snapshot
{
    u32 X;
    u32 Y;
    u32 TimePassed;
    tool EquippedTool;
};

#endif
