#if !defined(MAIN_H)
#define MAIN_H

enum direction
{
    Direction_None,
    Direction_East,
    Direction_North,
    Direction_West,
    Direction_South,
    Direction_Count,
};

struct v2i
{
    s32 x, y;
};

struct directions
{
    u32 Count;
    u8 *Data;
};

enum section_type
{
    Section_None,
    Section_Directions,
    Section_Branch,
};

struct option
{
    option *Next;
    struct section *FirstSection;
};

struct section
{
    section_type Type;
    section *Next;
    section *Parent;
    union
    {
        directions Directions;
        option *FirstOption;
    };
};

struct door
{
    v2i P0, P1;
    door *Next;
};

struct door_storage
{
    door *Doors[8192];
};

struct distance
{
    v2i P;
    u32 Distance;
    distance *Next;
};

struct distance_storage
{
    distance *Distances[8192];
};

struct room
{
    v2i P;
    union
    {
        u32 Distance;
        section *Section;
    };
};

struct linked_room
{
    room Room;
    linked_room *Next;
};

struct room_storage
{
    linked_room *Rooms[8192];
};

inline room
MakeRoom(v2i P, u32 Distance)
{
    room Result;
    Result.P = P;
    Result.Distance = Distance;
    return(Result);
}

inline room
MakeRoom(v2i P, section *Section)
{
    room Result;
    Result.P = P;
    Result.Section = Section;
    return(Result);
}

struct room_queue
{
    room Data[256];
    u32 FirstIndex;
    u32 LastIndex;
};

#endif
