#include "lib.h"
#include "main.h"

global_variable v2i DirectionVectors[Direction_Count] =
{
    {},
    {1,0},
    {0,-1},
    {-1,0},
    {0,1},
};

inline v2i
operator+(v2i A, v2i B)
{
    v2i Result = {A.x+B.x, A.y+B.y};
    return(Result);
}

inline b32
operator==(v2i A, v2i B)
{
    b32 Result = ((A.x == B.x) && (A.y == B.y));
    return(Result);
}

inline b32
operator<(v2i A, v2i B)
{
    b32 Result;
    if(A.y == B.y)
    {
        Result = (A.x < B.x);
    }
    else
    {
        Result = (A.y < B.y);
    }
    return(Result);
}

inline b32
IsEmpty(room_queue *Queue)
{
    b32 Result = (Queue->FirstIndex == Queue->LastIndex);
    return(Result);
}

inline void
Enqueue(room_queue *Queue, room Room)
{
    Queue->Data[Queue->LastIndex++] = Room;
    if(Queue->LastIndex == ArrayCount(Queue->Data))
    {
        Queue->LastIndex = 0;
    }
    Assert(!IsEmpty(Queue));
}

inline room
Dequeue(room_queue *Queue)
{
    Assert(!IsEmpty(Queue));
    room Result = Queue->Data[Queue->FirstIndex++];
    if(Queue->FirstIndex == ArrayCount(Queue->Data))
    {
        Queue->FirstIndex = 0;
    }
    return(Result);
}

internal door *
GetOrCreateDoor(door_storage *Storage, v2i P0, v2i P1, memory_arena *Arena)
{
    door *Result;

    if(P1 < P0)
    {
        Result = GetOrCreateDoor(Storage, P1, P0, Arena);
    }
    else
    {
        u32 Hash = P0.y*97 + P1.y*59 + P0.x*7 + P1.x*11;
        u32 HashIndex = Hash % ArrayCount(Storage->Doors);

        Result = 0;
        for(door *Door = Storage->Doors[HashIndex];
            Door;
            Door = Door->Next)
        {
            if((Door->P0 == P0) && (Door->P1 == P1))
            {
                Result = Door;
                break;
            }
        }

        if(!Result && Arena)
        {
            Result = PushStruct(Arena, door);
            Result->P0 = P0;
            Result->P1 = P1;
            Result->Next = Storage->Doors[HashIndex];
            Storage->Doors[HashIndex] = Result;
        }
    }

    return(Result);
}

internal void
PrintMap(door_storage *Storage)
{
    s32 MinX = INT_MAX;
    s32 MaxX = INT_MIN;
    s32 MinY = INT_MAX;
    s32 MaxY = INT_MIN;

    for(u32 HashIndex = 0;
        HashIndex < ArrayCount(Storage->Doors);
        ++HashIndex)
    {
        for(door *Door = Storage->Doors[HashIndex];
            Door;
            Door = Door->Next)
        {
            if(Door->P0.x < MinX)
            {
                MinX = Door->P0.x;
            }
            if(Door->P0.y < MinY)
            {
                MinY = Door->P0.y;
            }

            if(Door->P1.x > MaxX)
            {
                MaxX = Door->P1.x;
            }
            if(Door->P1.y > MaxY)
            {
                MaxY = Door->P1.y;
            }
        }
    }

    printf("#");
    for(s32 X = MinX;
        X <= MaxX;
        ++X)
    {
        printf("##");
    }
    printf("\n");

    for(s32 Y = MinY;
        Y <= MaxY;
        ++Y)
    {
        printf("#");
        for(s32 X = MinX;
            X <= MaxX;
            ++X)
        {
            if((X == 0) && (Y == 0))
            {
                printf("X");
            }
            else
            {
                printf(".");
            }
            v2i P0 = {X, Y};
            v2i P1 = {X+1, Y};
            if(GetOrCreateDoor(Storage, P0, P1, 0))
            {
                printf("|");
            }
            else
            {
                printf("#");
            }
        }
        printf("\n");

        printf("#");
        for(s32 X = MinX;
            X <= MaxX;
            ++X)
        {
            v2i P0 = {X, Y};
            v2i P1 = {X, Y+1};
            if(GetOrCreateDoor(Storage, P0, P1, 0))
            {
                printf("-");
            }
            else
            {
                printf("#");
            }
            printf("#");
        }
        printf("\n");
    }
}

internal b32
StoreDistance(memory_arena *Arena, distance_storage *Storage, v2i P, u32 DistanceValue)
{
    u32 Hash = P.y*97 + P.x*3;
    u32 HashIndex = Hash % ArrayCount(Storage->Distances);

    distance *FoundDistance = 0;
    for(distance *Distance = Storage->Distances[HashIndex];
        Distance;
        Distance = Distance->Next)
    {
        if(Distance->P == P)
        {
            FoundDistance = Distance;
            break;
        }
    }

    b32 Created = false;
    if(!FoundDistance)
    {
        Created = true;
        distance *Distance = PushStruct(Arena, distance);
        Distance->P = P;
        Distance->Distance = DistanceValue;
        Distance->Next = Storage->Distances[HashIndex];
        Storage->Distances[HashIndex] = Distance;
    }
    return(Created);
}

internal b32
StoreRoom(memory_arena *Arena, room_storage *Storage, room Room)
{
    u32 HashIndex = (Room.P.y*97 + Room.P.x*3 + ((umm)Room.Section >> 2)) % ArrayCount(Storage->Rooms);

    linked_room *Found = 0;
    for(linked_room *Link = Storage->Rooms[HashIndex];
        Link;
        Link = Link->Next)
    {
        if((Link->Room.P == Room.P) && (Link->Room.Section == Room.Section))
        {
            Found = Link;
            break;
        }
    }

    b32 Created = false;
    if(!Found)
    {
        Created = true;
        linked_room *Link = PushStruct(Arena, linked_room);
        Link->Room = Room;
        Link->Next = Storage->Rooms[HashIndex];
        Storage->Rooms[HashIndex] = Link;
    }
    return(Created);
}

internal void
FindDistancesToRooms(memory_arena *Arena, distance_storage *DistanceStorage, door_storage *DoorStorage)
{
    room_queue Queue = {};
    Enqueue(&Queue, {});
    StoreDistance(Arena, DistanceStorage, {}, 0);

    while(!IsEmpty(&Queue))
    {
        room Room = Dequeue(&Queue);
        u32 NewDistance = Room.Distance + 1;
        for(u32 DirIndex = Direction_None + 1;
            DirIndex < Direction_Count;
            ++DirIndex)
        {
            v2i DeltaP = DirectionVectors[DirIndex];
            v2i NewP = Room.P + DeltaP;
            if(GetOrCreateDoor(DoorStorage, Room.P, NewP, 0))
            {
                if(StoreDistance(Arena, DistanceStorage, NewP, NewDistance))
                {
                    Enqueue(&Queue, MakeRoom(NewP, NewDistance));
                }
            }
        }
    }
}

internal void
FindDoors(memory_arena *Arena, door_storage *DoorStorage, room_storage *RoomStorage, section *StartSection)
{
    room_queue Queue = {};
    Enqueue(&Queue, MakeRoom({}, StartSection));

    while(!IsEmpty(&Queue))
    {
        room Room = Dequeue(&Queue);
        if(Room.Section->Type == Section_Directions)
        {
            v2i P = Room.P;
            for(u32 DirectionIndex = 0;
                DirectionIndex < Room.Section->Directions.Count;
                ++DirectionIndex)
            {
                u8 Direction = Room.Section->Directions.Data[DirectionIndex];
                v2i DeltaP = DirectionVectors[Direction];
                v2i NewP = P + DeltaP;
                GetOrCreateDoor(DoorStorage, P, NewP, Arena);
                P = NewP;
            }
            section *Parent = Room.Section;
            while(Parent)
            {
                if(Parent->Next)
                {
                    room NewRoom = MakeRoom(P, Parent->Next);
                    if(StoreRoom(Arena, RoomStorage, NewRoom))
                    {
                        Enqueue(&Queue, NewRoom);
                    }
                    break;
                }
                else
                {
                    Parent = Parent->Parent;
                }
            }
        }
        else
        {
            Assert(Room.Section->Type == Section_Branch);
            for(option *Option = Room.Section->FirstOption;
                Option;
                Option = Option->Next)
            {
                room NewRoom = MakeRoom(Room.P, Option->FirstSection);
                if(StoreRoom(Arena, RoomStorage, NewRoom))
                {
                    Enqueue(&Queue, NewRoom);
                }
            }
        }
    }
}

internal void
PrintSections(section *FirstSection)
{
    for(section *Section = FirstSection;
        Section;
        Section = Section->Next)
    {
        if(Section->Type == Section_Directions)
        {
            for(u32 DirectionIndex = 0;
                DirectionIndex < Section->Directions.Count;
                ++DirectionIndex)
            {
                u8 Direction = Section->Directions.Data[DirectionIndex];
                switch(Direction)
                {
                    case Direction_East:
                    {
                        printf("E");
                    } break;

                    case Direction_North:
                    {
                        printf("N");
                    } break;

                    case Direction_West:
                    {
                        printf("W");
                    } break;

                    case Direction_South:
                    {
                        printf("S");
                    } break;

                    InvalidDefaultCase;
                }
            }
        }
        else
        {
            Assert(Section->Type == Section_Branch);
            printf("(");
            for(option *Option = Section->FirstOption;
                Option;
                Option = Option->Next)
            {
                PrintSections(Option->FirstSection);
                if(Option->Next)
                {
                    printf("|");
                }
            }
            printf(")");
        }
    }
}

internal void
PrintRegex(section *FirstSection)
{
    printf("^");
    PrintSections(FirstSection);
    printf("$\n");
}

internal section *
ParseDirections(memory_arena *Arena, parser *Parser, section *Parent)
{
    char *OnePastLastDirection = Parser->At;
    while((*OnePastLastDirection == 'E') ||
          (*OnePastLastDirection == 'N') ||
          (*OnePastLastDirection == 'W') ||
          (*OnePastLastDirection == 'S'))
    {
        ++OnePastLastDirection;
    }
    directions Directions;
    Directions.Count = (u32)(OnePastLastDirection - Parser->At);
    Assert(Directions.Count);
    Directions.Data = PushArray(Arena, Directions.Count, u8);
    u8 *Dest = Directions.Data;
    while(Parser->At != OnePastLastDirection)
    {
        direction Direction = Direction_None;
        switch(*Parser->At++)
        {
            case 'E':
            {
                Direction = Direction_East;
            } break;

            case 'N':
            {
                Direction = Direction_North;
            } break;

            case 'W':
            {
                Direction = Direction_West;
            } break;

            case 'S':
            {
                Direction = Direction_South;
            } break;

            InvalidDefaultCase;
        }
        *Dest++ = (u8)Direction;
    }
    section *Result = PushStruct(Arena, section);
    Result->Type = Section_Directions;
    Result->Next = 0;
    Result->Parent = Parent;
    Result->Directions = Directions;
    return(Result);
}

internal section *ParseRoute(memory_arena *Arena, parser *Parser, section *Parent);

internal section *
ParseBranch(memory_arena *Arena, parser *Parser, section *Parent)
{
    SkipChar(Parser, '(');
    section *Result = PushStruct(Arena, section);
    Result->Type = Section_Branch;
    Result->Next = 0;
    Result->Parent = Parent;
    Result->FirstOption = PushStruct(Arena, option);
    Result->FirstOption->FirstSection = ParseRoute(Arena, Parser, Result);
    option *PrevOption = Result->FirstOption;
    while(Parser->At[0] == '|')
    {
        ++Parser->At;
        option *Option = PushStruct(Arena, option);
        Option->Next = 0;
        section *Section = ParseRoute(Arena, Parser, Result);
        if(!Section)
        {
            Section = PushStruct(Arena, section);
            Section->Type = Section_Directions;
            Section->Next = 0;
            Section->Parent = Result;
            Section->Directions = {};
        }
        Option->FirstSection = Section;
        PrevOption->Next = Option;
        PrevOption = Option;
    }
    SkipChar(Parser, ')');
    return(Result);
}

internal section *
ParseRoute(memory_arena *Arena, parser *Parser, section *Parent)
{
    section *Result = 0;
    section *PrevSection = 0;

    do
    {
        section *Section = 0;
        switch(Parser->At[0])
        {
            case 'E':
            case 'N':
            case 'W':
            case 'S':
            {
                Section = ParseDirections(Arena, Parser, Parent);
            } break;

            case '(':
            {
                Section = ParseBranch(Arena, Parser, Parent);
            } break;
        }

        if(PrevSection)
        {
            PrevSection->Next = Section;
        }
        else
        {
            Result = Section;
        }

        PrevSection = Section;
    } while(PrevSection);

    return(Result);
}

internal section *
ParseInput(memory_arena *Arena, char *Input)
{
    parser Parser = {Input};
    SkipChar(&Parser, '^');
    section *Result = ParseRoute(Arena, &Parser, 0);
    SkipChar(&Parser, '$');
    return(Result);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        memory_index ArenaSize = Megabytes(64);
        void *ArenaMemory = malloc(ArenaSize);
        memory_arena Arena;
        InitializeArena(&Arena, ArenaSize, ArenaMemory);

        section *FirstSection = ParseInput(&Arena, Input);
        //PrintRegex(FirstSection);

        door_storage *DoorStorage = PushStruct(&Arena, door_storage);
        ZeroStruct(*DoorStorage);
        room_storage *RoomStorage = PushStruct(&Arena, room_storage);
        ZeroStruct(*RoomStorage);
        FindDoors(&Arena, DoorStorage, RoomStorage, FirstSection);
        //PrintMap(DoorStorage);

        distance_storage *DistanceStorage = PushStruct(&Arena, distance_storage);
        ZeroStruct(*DistanceStorage);
        FindDistancesToRooms(&Arena, DistanceStorage, DoorStorage);

        u32 MaxDistance = 0;
        u32 FarRoomCount = 0;
        for(u32 HashIndex = 0;
            HashIndex < ArrayCount(DistanceStorage->Distances);
            ++HashIndex)
        {
            for(distance *Dist = DistanceStorage->Distances[HashIndex];
                Dist;
                Dist = Dist->Next)
            {
                if(Dist->Distance > MaxDistance)
                {
                    MaxDistance = Dist->Distance;
                }
                if(Dist->Distance >= 1000)
                {
                    ++FarRoomCount;
                }
            }
        }

        printf("%u\n", MaxDistance);
        printf("%u\n", FarRoomCount);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
