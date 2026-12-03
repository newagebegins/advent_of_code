#if !defined(MAIN_H)
#define MAIN_H

#define DEBUG_OUTPUT 0

enum cell
{
    Cell_Open,
    Cell_Trees,
    Cell_Lumberyard,
};

struct parsed_input
{
    u32 MapWidth;
    u32 MapHeight;
    u8 *Map;
};

struct map_stats
{
    u32 TreeCount;
    u32 LumberyardCount;
};

#endif
