#include "lib.h"
#include "main.h"

inline s8 *
GetCellPtr(map Map, s32 X, s32 Y)
{
    Assert((X >= 0) && (X < Map.Width));
    Assert((Y >= 0) && (Y < Map.Height));
    s8 *Result = Map.Data + Y*Map.Width + X;
    return(Result);
}

inline s8
GetCell(map Map, s32 X, s32 Y)
{
    s8 Result = *GetCellPtr(Map, X, Y);
    return(Result);
}

inline s8
GetCell(map Map, v2i P)
{
    s8 Result = *GetCellPtr(Map, P.X, P.Y);
    return(Result);
}

inline void
SetCell(map Map, s32 X, s32 Y, s8 Value)
{
    *GetCellPtr(Map, X, Y) = Value;
}

inline void
SetCell(map Map, v2i P, s8 Value)
{
    *GetCellPtr(Map, P.X, P.Y) = Value;
}

inline unit *
GetUnitFromCell(units Units, s8 Cell)
{
    s8 UnitIndex = Cell - Cell_Unit;
    Assert(UnitIndex >= 0);
    Assert(UnitIndex < Units.Count);
    unit *Result = Units.Data + UnitIndex;
    return(Result);
}

#if DEBUG_OUTPUT
#define DEBUGPrintState(Map, Units, ...) printf(__VA_ARGS__); DEBUGPrintState_(Map, Units);

internal void
DEBUGPrintState_(map Map, units Units)
{
    static unit *LineUnits[64];
    for(s32 Y = 0;
        Y < Map.Height;
        ++Y)
    {
        u32 LineUnitCount = 0;
        for(s32 X = 0;
            X < Map.Width;
            ++X)
        {
            s8 Cell = GetCell(Map, X, Y);
            switch(Cell)
            {
                case Cell_Empty:
                {
                    printf(".");
                } break;

                case Cell_Wall:
                {
                    printf("#");
                } break;

                default:
                {
                    unit *Unit = GetUnitFromCell(Units, Cell);
                    Assert(Unit->HP > 0);
                    Assert(LineUnitCount < ArrayCount(LineUnits));
                    LineUnits[LineUnitCount++] = Unit;
                    if(Unit->Type == Unit_Elf)
                    {
                        printf("E");
                    }
                    else
                    {
                        printf("G");
                    }
                } break;
            }
        }
        printf("  ");
        for(u32 LineUnitIndex = 0;
            LineUnitIndex < LineUnitCount;
            ++LineUnitIndex)
        {
            if(LineUnitIndex != 0)
            {
                printf(", ");
            }
            unit *Unit = LineUnits[LineUnitIndex];
            printf("%c(%d)", (Unit->Type == Unit_Elf ? 'E' : 'G'), Unit->HP);
        }
        printf("\n");
    }
    printf("\n");
}

internal void
DEBUGPrintDistanceMap(map Map, v2i TargetP)
{
    for(s32 Y = 0;
        Y < Map.Height;
        ++Y)
    {
        for(s32 X = 0;
            X < Map.Width;
            ++X)
        {
            if((X == TargetP.X) && (Y == TargetP.Y))
            {
                printf(" X ");
            }
            else
            {
                s8 Cell = GetCell(Map, X, Y);
                if(Cell < 0)
                {
                    printf(" . ");
                }
                else
                {
                    printf("%3d", Cell);
                }
            }
        }
        printf("\n");
    }
    printf("\n");
}
#else
#define DEBUGPrintState(...)
#endif

inline map
CreateMap(s32 Width, s32 Height)
{
    map Result;
    Result.Width = Width;
    Result.Height = Height;
    Result.Data = (s8 *)malloc(Width * Height * sizeof(s8));
    return(Result);
}

inline void
ClearMap(map Map, s8 Value)
{
    for(s32 Index = 0;
        Index < (Map.Width*Map.Height);
        ++Index)
    {
        Map.Data[Index] = Value;
    }
}

inline units
CreateUnits(s32 Count)
{
    units Result;
    Result.Count = Count;
    Result.Data = (unit *)malloc(Count * sizeof(unit));
    return(Result);
}

inline void
CopyMapData(map Source, map Dest)
{
    s32 Count = Source.Width * Source.Height;
    for(s32 Index = 0;
        Index < Count;
        ++Index)
    {
        Dest.Data[Index] = Source.Data[Index];
    }
}

inline void
CopyUnitsData(units Source, units Dest)
{
    for(s8 UnitIndex = 0;
        UnitIndex < Source.Count;
        ++UnitIndex)
    {
        Dest.Data[UnitIndex] = Source.Data[UnitIndex];
    }
}

inline s32
GetDistance(v2i A, v2i B)
{
    s32 Result = AbsoluteValue(A.X - B.X) + AbsoluteValue(A.Y - B.Y);
    return(Result);
}

inline p_queue
CreatePQueue(u32 Capacity)
{
    p_queue Result = {};
    Result.Capacity = Capacity;
    Result.Data = (v2i *)malloc(Capacity * sizeof(v2i));
    return(Result);
}

inline b32
IsEmpty(p_queue *Queue)
{
    b32 Result = (Queue->FirstIndex == Queue->LastIndex);
    return(Result);
}

inline void
Clear(p_queue *Queue)
{
    Queue->FirstIndex = 0;
    Queue->LastIndex = 0;
}

inline void
Enqueue(p_queue *Queue, v2i P)
{
    Assert(Queue->LastIndex < Queue->Capacity);
    Queue->Data[Queue->LastIndex++] = P;
    if(Queue->LastIndex == Queue->Capacity)
    {
        Queue->LastIndex = 0;
    }
    Assert(Queue->LastIndex != Queue->FirstIndex);
}

inline v2i
Dequeue(p_queue *Queue)
{
    Assert(!IsEmpty(Queue));
    Assert(Queue->FirstIndex < Queue->Capacity);
    v2i Result = Queue->Data[Queue->FirstIndex++];
    if(Queue->FirstIndex == Queue->Capacity)
    {
        Queue->FirstIndex = 0;
    }
    return(Result);
}

inline b32
IsLess(v2i A, v2i B)
{
    b32 Result;
    if(A.Y < B.Y)
    {
        Result = true;
    }
    else if(A.Y == B.Y)
    {
        Result = (A.X <= B.X);
    }
    else
    {
        Result = false;
    }
    return(Result);
}

internal parsed_input
ParseInput(char *Input)
{
    parsed_input Result = {};

    char *FirstLineEnd = Input;
    while(!IsEndOfLine(*FirstLineEnd))
    {
        ++FirstLineEnd;
    }
    s32 MapWidth = (u32)(FirstLineEnd - Input);

    s32 MapHeight = 0;
    s32 UnitCount = 0;
    for(char *At = Input;
        *At;
        ++At)
    {
        switch(*At)
        {
            case '\n':
            {
                ++MapHeight;
            } break;

            case 'G':
            case 'E':
            {
                ++UnitCount;
            } break;
        }
    }

    Result.Map = CreateMap(MapWidth, MapHeight);
    Result.Units = CreateUnits(UnitCount);

    char *InputAt = Input;
    s8 UnitIndex = 0;

    for(s32 Y = 0;
        Y < Result.Map.Height;
        ++Y)
    {
        for(s32 X = 0;
            X < Result.Map.Width;
            ++X, ++InputAt)
        {
            s8 Cell = Cell_Empty;
            switch(*InputAt)
            {
                case '.':
                {
                    // NOTE(slava): Nothing to do
                } break;

                case '#':
                {
                    Cell = Cell_Wall;
                } break;

                case 'E':
                case 'G':
                {
                    Cell = Cell_Unit + UnitIndex;

                    unit *Unit = Result.Units.Data + UnitIndex++;
                    Unit->Type = ((*InputAt == 'E') ? Unit_Elf : Unit_Goblin);
                    Unit->P = {X, Y};
                    Unit->HP = 200;
                } break;

                InvalidDefaultCase;
            }
            SetCell(Result.Map, X, Y, Cell);
        }

        while(IsWhitespace(*InputAt))
        {
            ++InputAt;
        }
    }

    Assert(*InputAt == 0);
    Assert(UnitIndex == Result.Units.Count);

    return(Result);
}

internal void
SortUnits(units Units, map Map)
{
    for(s32 Index = 1;
        Index < Units.Count;
        ++Index)
    {
        unit Key = Units.Data[Index];
        s32 NewIndex = Index - 1;
        while((NewIndex >= 0) && IsLess(Key.P, Units.Data[NewIndex].P))
        {
            Units.Data[NewIndex + 1] = Units.Data[NewIndex];
            --NewIndex;
        }
        Units.Data[NewIndex + 1] = Key;
    }

    // NOTE(slava): Update unit indices on the map after sorting.
    for(s8 UnitIndex = 0;
        UnitIndex < Units.Count;
        ++UnitIndex)
    {
        unit *Unit = Units.Data + UnitIndex;
        if(Unit->HP > 0)
        {
            Assert(GetCell(Map, Unit->P) >= Cell_Unit);
            SetCell(Map, Unit->P, Cell_Unit + UnitIndex);
        }
    }
}

internal u32
CountUnitsOfType(units Units, unit_type Type)
{
    u32 Result = 0;
    for(s8 UnitIndex = 0;
        UnitIndex < Units.Count;
        ++UnitIndex)
    {
        unit *Unit = Units.Data + UnitIndex;
        if((Unit->HP > 0) && (Unit->Type == Type))
        {
            ++Result;
        }
    }
    return(Result);
}

internal b32
UnitsOfTypeExist(units Units, unit_type Type)
{
    b32 Result = false;
    for(s8 UnitIndex = 0;
        UnitIndex < Units.Count;
        ++UnitIndex)
    {
        unit *Unit = Units.Data + UnitIndex;
        if((Unit->HP > 0) && (Unit->Type == Type))
        {
            Result = true;
            break;
        }
    }
    return(Result);
}

global_variable v2i Directions[] =
{
    {0, -1},
    {-1, 0},
    {1, 0},
    {0, 1},
};

internal void
TryMove(map Map, units Units, map DistanceMap, p_queue *PQueue, s8 UnitIndex, map QueuedMap)
{
    unit *Unit = Units.Data + UnitIndex;

    ClearMap(DistanceMap, -1);
    SetCell(DistanceMap, Unit->P, 0);

    Clear(PQueue);
    Enqueue(PQueue, Unit->P);

    s32 TargetDistance = INT_MAX;
    // NOTE(slava): Position adjacent to the nearest target.
    v2i TargetP = {INT_MAX, INT_MAX};

    while(!IsEmpty(PQueue))
    {
        v2i P = Dequeue(PQueue);
        s8 CurrentDistance = GetCell(DistanceMap, P);
        if(CurrentDistance > TargetDistance)
        {
            break;
        }
        for(u32 DirectionIndex = 0;
            DirectionIndex < ArrayCount(Directions);
            ++DirectionIndex)
        {
            v2i Direction = Directions[DirectionIndex];
            v2i NewP = P + Direction;
            s8 Cell = GetCell(Map, NewP);
            if(Cell >= Cell_Unit)
            {
                unit *OtherUnit = GetUnitFromCell(Units, Cell);
                // NOTE(slava): We must find all possible
                // target units that are equally far from
                // the moving unit. Just picking the first
                // found target can produce incorrect results.
                if((OtherUnit->Type != Unit->Type) &&
                   IsLess(P, TargetP))
                {
                    TargetP = P;
                    Assert((TargetDistance == INT_MAX) || (TargetDistance == CurrentDistance));
                    TargetDistance = CurrentDistance;
                    break;
                }
            }
            else if((Cell == Cell_Empty) && (TargetDistance == INT_MAX))
            {
                if(GetCell(DistanceMap, NewP) < 0)
                {
                    Enqueue(PQueue, NewP);
                    SetCell(DistanceMap, NewP, CurrentDistance + 1);
                }
            }
        }
    }

    if((0 < TargetDistance) && (TargetDistance < INT_MAX))
    {
        // NOTE(slava): Find path from TargetP back to Unit->P.

        Clear(PQueue);
        Enqueue(PQueue, TargetP);

        ClearMap(QueuedMap, 0);
        SetCell(QueuedMap, TargetP, 1);

        v2i MoveP = {INT_MAX, INT_MAX};

        while(!IsEmpty(PQueue))
        {
            v2i P = Dequeue(PQueue);
            s8 Distance = GetCell(DistanceMap, P);
            Assert(Distance >= 1);
            if(Distance == 1)
            {
                if(IsLess(P, MoveP))
                {
                    MoveP = P;
                }
            }
            else
            {
                for(u32 DirectionIndex = 0;
                    DirectionIndex < ArrayCount(Directions);
                    ++DirectionIndex)
                {
                    v2i NewP = P + Directions[DirectionIndex];
                    if((GetCell(DistanceMap, NewP) == (Distance - 1)) &&
                       !GetCell(QueuedMap, NewP))
                    {
                        Enqueue(PQueue, NewP);
                        SetCell(QueuedMap, NewP, 1);
                    }
                }                
            }
        }

        // NOTE(slava): Actually move the unit
        Assert(GetCell(Map, Unit->P) == Cell_Unit + UnitIndex);
        SetCell(Map, Unit->P, Cell_Empty);
        Assert(GetDistance(Unit->P, MoveP) == 1);
        Unit->P = MoveP;
        Assert(GetCell(Map, Unit->P) == Cell_Empty);
        SetCell(Map, Unit->P, Cell_Unit + UnitIndex);
    }
}

internal void
TryAttack(map Map, units Units, attack_powers AttackPowers, unit *Unit)
{
    unit *EnemyToAttack = 0;
    s32 MinEnemyHP = INT_MAX;
    for(u32 DirectionIndex = 0;
        DirectionIndex < ArrayCount(Directions);
        ++DirectionIndex)
    {
        v2i CheckedP = Unit->P + Directions[DirectionIndex];
        s8 Cell = GetCell(Map, CheckedP);
        if(Cell >= Cell_Unit)
        {
            unit *OtherUnit = GetUnitFromCell(Units, Cell);
            if((OtherUnit->Type != Unit->Type) &&
               (OtherUnit->HP < MinEnemyHP))
            {
                Assert(OtherUnit->HP > 0);
                EnemyToAttack = OtherUnit;
                MinEnemyHP = OtherUnit->HP;
            }
        }
    }
    if(EnemyToAttack)
    {
        EnemyToAttack->HP -= AttackPowers.Data[Unit->Type];
        if(EnemyToAttack->HP <= 0)
        {
            SetCell(Map, EnemyToAttack->P, Cell_Empty);
        }
    }
}

internal b32
DoRound(map Map, units Units, attack_powers AttackPowers, map DistanceMap, p_queue *PQueue, map QueuedMap)
{
    b32 IsFullRound = true;

    SortUnits(Units, Map);

    for(s8 UnitIndex = 0;
        UnitIndex < Units.Count;
        ++UnitIndex)
    {
        unit *Unit = Units.Data + UnitIndex;
        if(Unit->HP > 0)
        {
            Assert(GetCell(Map, Unit->P) == Cell_Unit + UnitIndex);
            if(!UnitsOfTypeExist(Units, (unit_type)!Unit->Type))
            {
                IsFullRound = false;
                break;
            }

            TryMove(Map, Units, DistanceMap, PQueue, UnitIndex, QueuedMap);
            TryAttack(Map, Units, AttackPowers, Unit);
        }
    }

    return(IsFullRound);
}

internal u32
SimulateBattle(parsed_input Input, map Map, units Units,
               map DistanceMap, p_queue *PQueue, map QueuedMap,
               s32 ElfAttackPower)
{
    CopyMapData(Input.Map, Map);
    CopyUnitsData(Input.Units, Units);

    attack_powers AttackPowers;
    AttackPowers.Data[Unit_Elf] = ElfAttackPower;
    AttackPowers.Data[Unit_Goblin] = 3;

    DEBUGPrintState(Map, Units, "Initially:\n");
    u32 RoundCount = 0;
    while(DoRound(Map, Units, AttackPowers, DistanceMap, PQueue, QueuedMap))
    {
        ++RoundCount;
        DEBUGPrintState(Map, Units, "After %u round(s)\n", RoundCount);
    }
    DEBUGPrintState(Map, Units, "End of battle:\n");

    return(RoundCount);
}

internal void
PrintOutcome(units Units, u32 RoundCount)
{
    s32 TotalHP = 0;
    for(s8 UnitIndex = 0;
        UnitIndex < Units.Count;
        ++UnitIndex)
    {
        unit *Unit = Units.Data + UnitIndex;
        if(Unit->HP > 0)
        {
            TotalHP += Unit->HP;
        }
    }
    printf("%d\n", RoundCount * TotalHP);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        parsed_input ParsedInput = ParseInput(Input);

        map DistanceMap = CreateMap(ParsedInput.Map.Width, ParsedInput.Map.Height);
        map QueuedMap = CreateMap(ParsedInput.Map.Width, ParsedInput.Map.Height);
        p_queue PQueue = CreatePQueue(ParsedInput.Map.Width*ParsedInput.Map.Height);

        map Map = CreateMap(ParsedInput.Map.Width, ParsedInput.Map.Height);
        units Units = CreateUnits(ParsedInput.Units.Count);

        // NOTE(slava): Part 1
        {
            u32 RoundCount = SimulateBattle(ParsedInput, Map, Units, DistanceMap, &PQueue, QueuedMap, 3);
            PrintOutcome(Units, RoundCount);
        }

        // NOTE(slava): Part 2
        {
            u32 InitialElfCount = CountUnitsOfType(ParsedInput.Units, Unit_Elf);
            u32 RoundCount;

            for(s32 ElfAttackPower = 4;
                ;
                ++ElfAttackPower)
            {
                //printf("ElfAttackPower=%d\n", ElfAttackPower);
                RoundCount = SimulateBattle(ParsedInput, Map, Units, DistanceMap, &PQueue, QueuedMap, ElfAttackPower);
                if(CountUnitsOfType(Units, Unit_Elf) == InitialElfCount)
                {
                    break;
                }
            }

            PrintOutcome(Units, RoundCount);
        }
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
