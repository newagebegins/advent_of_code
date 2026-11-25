#include "lib.h"
#include "main.h"

internal void
ClearMap(map Map, s8 Value)
{
    for(s32 Index = 0;
        Index < (Map.Width*Map.Height);
        ++Index)
    {
        Map.Data[Index] = Value;
    }
}

inline s32
GetDistance(v2i A, v2i B)
{
    s32 Result = AbsoluteValue(A.X - B.X) + AbsoluteValue(A.Y - B.Y);
    return(Result);
}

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

inline unit *
GetUnitFromCell(state *State, s8 Cell)
{
    s8 UnitIndex = Cell - Cell_Unit;
    Assert(UnitIndex >= 0);
    Assert(UnitIndex < State->UnitCount);
    unit *Result = State->Units + UnitIndex;
    return(Result);
}

internal state
ParseInput(char *Input)
{
    state Result = {};

    char *FirstLineEnd = Input;
    while(!IsEndOfLine(*FirstLineEnd))
    {
        ++FirstLineEnd;
    }
    Result.Map.Width = (u32)(FirstLineEnd - Input);

    for(char *At = Input;
        *At;
        ++At)
    {
        switch(*At)
        {
            case '\n':
            {
                ++Result.Map.Height;
            } break;

            case 'G':
            case 'E':
            {
                ++Result.UnitCount;
            } break;
        }
    }

    Result.Map.Data = (s8 *)malloc(Result.Map.Width * Result.Map.Height * sizeof(s8));
    Result.Units = (unit *)malloc(Result.UnitCount * sizeof(unit));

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

                    unit *Unit = Result.Units + UnitIndex++;
                    Unit->Type = ((*InputAt == 'E') ? Unit_Elf : Unit_Goblin);
                    Unit->P = {X, Y};
                    Unit->HP = MAX_HP;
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
    Assert(UnitIndex == Result.UnitCount);

    return(Result);
}

internal void
PrintState(state *State)
{
    static unit *LineUnits[64];
    for(s32 Y = 0;
        Y < State->Map.Height;
        ++Y)
    {
        u32 LineUnitCount = 0;
        for(s32 X = 0;
            X < State->Map.Width;
            ++X)
        {
            s8 Cell = GetCell(State->Map, X, Y);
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
                    unit *Unit = GetUnitFromCell(State, Cell);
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
PrintDistanceMap(map Map, v2i TargetP)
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

internal void
SortUnits(state *State)
{
    for(s32 Index = 1;
        Index < State->UnitCount;
        ++Index)
    {
        unit Key = State->Units[Index];
        s32 NewIndex = Index - 1;
        while((NewIndex >= 0) && IsLess(Key.P, State->Units[NewIndex].P))
        {
            State->Units[NewIndex + 1] = State->Units[NewIndex];
            --NewIndex;
        }
        State->Units[NewIndex + 1] = Key;
    }

    // NOTE(slava): Update unit indices on the map after sorting.
    for(s8 UnitIndex = 0;
        UnitIndex < State->UnitCount;
        ++UnitIndex)
    {
        unit *Unit = State->Units + UnitIndex;
        if(Unit->HP > 0)
        {
            Assert(GetCell(State->Map, Unit->P) >= Cell_Unit);
            SetCell(State->Map, Unit->P, Cell_Unit + UnitIndex);
        }
    }
}

internal b32
UnitsOfTypeExist(state *State, unit_type Type)
{
    b32 Result = false;
    for(s8 UnitIndex = 0;
        UnitIndex < State->UnitCount;
        ++UnitIndex)
    {
        unit *Unit = State->Units + UnitIndex;
        if((Unit->HP > 0) && (Unit->Type == Type))
        {
            Result = true;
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
TryMove(state *State, map DistanceMap, p_queue *PQueue, s8 UnitIndex, map QueuedMap)
{
    unit *Unit = State->Units + UnitIndex;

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
            s8 Cell = GetCell(State->Map, NewP);
            if(Cell >= Cell_Unit)
            {
                unit *OtherUnit = GetUnitFromCell(State, Cell);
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

        //PrintState(State);
        //printf("%d\n", TargetDistance);
        //PrintDistanceMap(DistanceMap, TargetP);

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
        Assert(GetCell(State->Map, Unit->P) == Cell_Unit + UnitIndex);
        SetCell(State->Map, Unit->P, Cell_Empty);
        Assert(GetDistance(Unit->P, MoveP) == 1);
        Unit->P = MoveP;
        Assert(GetCell(State->Map, Unit->P) == Cell_Empty);
        SetCell(State->Map, Unit->P, Cell_Unit + UnitIndex);
    }
}

internal void
TryAttack(state *State, unit *Unit)
{
    unit *EnemyToAttack = 0;
    s32 MinEnemyHP = INT_MAX;
    for(u32 DirectionIndex = 0;
        DirectionIndex < ArrayCount(Directions);
        ++DirectionIndex)
    {
        v2i CheckedP = Unit->P + Directions[DirectionIndex];
        s8 Cell = GetCell(State->Map, CheckedP);
        if(Cell >= Cell_Unit)
        {
            unit *OtherUnit = GetUnitFromCell(State, Cell);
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
        EnemyToAttack->HP -= ATTACK_POWER;
        if(EnemyToAttack->HP <= 0)
        {
            SetCell(State->Map, EnemyToAttack->P, Cell_Empty);
        }
    }
}

internal b32
DoRound(state *State, map DistanceMap, p_queue *PQueue, map QueuedMap)
{
    b32 IsFullRound = true;

    SortUnits(State);

    for(s8 UnitIndex = 0;
        UnitIndex < State->UnitCount;
        ++UnitIndex)
    {
        unit *Unit = State->Units + UnitIndex;
        if(Unit->HP > 0)
        {
            Assert(GetCell(State->Map, Unit->P) == Cell_Unit + UnitIndex);
            if(!UnitsOfTypeExist(State, (unit_type)!Unit->Type))
            {
                IsFullRound = false;
                break;
            }

            TryMove(State, DistanceMap, PQueue, UnitIndex, QueuedMap);
            TryAttack(State, Unit);
        }
    }

    return(IsFullRound);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        state State = ParseInput(Input);

        map DistanceMap;
        DistanceMap.Width = State.Map.Width;
        DistanceMap.Height = State.Map.Height;
        DistanceMap.Data = (s8 *)malloc(DistanceMap.Width * DistanceMap.Height * sizeof(s8));

        map QueuedMap;
        QueuedMap.Width = State.Map.Width;
        QueuedMap.Height = State.Map.Height;
        QueuedMap.Data = (s8 *)malloc(QueuedMap.Width * QueuedMap.Height * sizeof(s8));

        p_queue PQueue = {};
        PQueue.Capacity = State.Map.Width*State.Map.Height;
        PQueue.Data = (v2i *)malloc(PQueue.Capacity * sizeof(v2i));

#if DEBUG_OUTPUT
        printf("Initially:\n");
        PrintState(&State);
#endif
        u32 RoundCount = 0;
        while(DoRound(&State, DistanceMap, &PQueue, QueuedMap))
        {
            ++RoundCount;
#if DEBUG_OUTPUT
            printf("After %u round%s\n", RoundCount, (RoundCount > 1) ? "s:" : ":");
            PrintState(&State);
#endif
        }
#if DEBUG_OUTPUT
        printf("End of battle:\n");
        PrintState(&State);
#endif

        s32 TotalHP = 0;
        for(s8 UnitIndex = 0;
            UnitIndex < State.UnitCount;
            ++UnitIndex)
        {
            unit *Unit = State.Units + UnitIndex;
            if(Unit->HP > 0)
            {
                TotalHP += Unit->HP;
            }
        }
#if DEBUG_OUTPUT
        printf("%d * %d =\n", RoundCount, TotalHP);
#endif
        printf("%d\n", RoundCount * TotalHP);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
