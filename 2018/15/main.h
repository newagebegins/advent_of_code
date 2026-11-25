#if !defined(MAIN_H)
#define MAIN_H

#define DEBUG_OUTPUT 0

struct v2i
{
    s32 X;
    s32 Y;
};

inline v2i
operator+(v2i A, v2i B)
{
    v2i Result;
    Result.X = A.X + B.X;
    Result.Y = A.Y + B.Y;
    return(Result);
}

enum unit_type
{
    Unit_Elf = 0,
    Unit_Goblin = 1,
};

struct unit
{
    unit_type Type;
    v2i P;
    s32 HP;
};

enum cell_type
{
    Cell_Empty,
    Cell_Wall,
    Cell_Unit,
};

struct map
{
    s32 Width;
    s32 Height;
    s8 *Data;
};

struct state
{
    map Map;
    s32 UnitCount;
    unit *Units;
};

#define ATTACK_POWER 3
#define MAX_HP 200

struct p_queue
{
    v2i *Data;
    u32 Capacity;
    u32 FirstIndex;
    u32 LastIndex;
};

#endif
