#if !defined(MAIN_H)
#define MAIN_H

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

#endif
