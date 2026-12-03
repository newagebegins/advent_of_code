#include "lib.h"
#include "main.h"

// NOTE(slava): Map contains 1-cell empty margin

internal void
SimulateOneMinute(u32 MapWidth, u32 MapHeight, u8 *In, u8 *Out)
{
#define C(M, X, Y) (M)[(Y)*MapWidth + (X)]
    for(u32 Y = 1;
        (Y + 1) < MapHeight;
        ++Y)
    {
        for(u32 X = 1;
            (X + 1) < MapWidth;
            ++X)
        {
            u8 InputCell = C(In, X, Y);

            u8 AdjacentCells[8] =
            {
                C(In,X-1,Y-1), C(In,X,Y-1), C(In,X+1,Y-1),
                C(In,X-1,Y+0),              C(In,X+1,Y+0),
                C(In,X-1,Y+1), C(In,X,Y+1), C(In,X+1,Y+1),
            };

            u32 AdjacentTreeCount = 0;
            u32 AdjacentLumberyardCount = 0;

            for(u32 AdjacentIndex = 0;
                AdjacentIndex < ArrayCount(AdjacentCells);
                ++AdjacentIndex)
            {
                u8 Adjacent = AdjacentCells[AdjacentIndex];
                if(Adjacent == Cell_Trees)
                {
                    ++AdjacentTreeCount;
                }
                else if(Adjacent == Cell_Lumberyard)
                {
                    ++AdjacentLumberyardCount;
                }
            }

            u8 OutputCell = InputCell;

            switch(InputCell)
            {
                case Cell_Open:
                {
                    if(AdjacentTreeCount >= 3)
                    {
                        OutputCell = Cell_Trees;
                    }
                } break;

                case Cell_Trees:
                {
                    if(AdjacentLumberyardCount >= 3)
                    {
                        OutputCell = Cell_Lumberyard;
                    }
                } break;

                case Cell_Lumberyard:
                {
                    if((AdjacentLumberyardCount == 0) || (AdjacentTreeCount == 0))
                    {
                        OutputCell = Cell_Open;
                    }
                } break;

                InvalidDefaultCase;
            }

            C(Out, X, Y) = OutputCell;
        }
    }
#undef C
}

internal parsed_input
ParseInput(char *Input)
{
    parsed_input Result = {};
    char *FirstEndOfLine = Input;
    while(*FirstEndOfLine && !IsEndOfLine(*FirstEndOfLine))
    {
        ++FirstEndOfLine;
    }
    Result.MapWidth = (u32)(FirstEndOfLine - Input) + 2;
    Result.MapHeight = CountLines(Input) + 2;
    Result.Map = (u8 *)calloc(Result.MapWidth * Result.MapHeight, sizeof(u8));

    char *Source = Input;
    u8 *Dest = Result.Map;

    for(u32 Y = 1;
        (Y+1) < Result.MapHeight;
        ++Y)
    {
        for(u32 X = 1;
            (X+1) < Result.MapWidth;
            ++X)
        {
            cell Cell = Cell_Open;
            switch(*Source++)
            {
                case '.':
                {
                    // NOTE(slava): Nothing to do.
                } break;

                case '|':
                {
                    Cell = Cell_Trees;
                } break;

                case '#':
                {
                    Cell = Cell_Lumberyard;
                } break;

                InvalidDefaultCase;
            }
            Dest[Y*Result.MapWidth + X] = (u8)Cell;
        }

        while(*Source && IsWhitespace(*Source))
        {
            ++Source;
        }
    }

    return(Result);
}

internal void
PrintMap(u32 MapWidth, u32 MapHeight, u8 *Map)
{
    for(u32 Y = 1;
        (Y + 1) < MapHeight;
        ++Y)
    {
        for(u32 X = 1;
            (X + 1) < MapWidth;
            ++X)
        {
            u8 Cell = Map[Y*MapWidth + X];
            char Char = '.';
            switch(Cell)
            {
                case Cell_Open:
                {
                    // NOTE(slava): Nothing to do
                } break;

                case Cell_Trees:
                {
                    Char = '|';
                } break;

                case Cell_Lumberyard:
                {
                    Char = '#';
                } break;

                InvalidDefaultCase;
            }
            printf("%c", Char);
        }
        printf("\n");
    }
    printf("\n");
}

internal u32
CalculateTotalResourceValue(u32 CellCount, u8 *Map)
{
    u32 TreeCount = 0;
    u32 LumberyardCount = 0;
    for(u32 Index = 0;
        Index < CellCount;
        ++Index)
    {
        u8 Cell = Map[Index];
        if(Cell == Cell_Trees)
        {
            ++TreeCount;
        }
        else if(Cell == Cell_Lumberyard)
        {
            ++LumberyardCount;
        }
    }
    u32 Result = TreeCount * LumberyardCount;
    return(Result);
}

internal void
Simulate(parsed_input Parsed, u64 MinuteCount)
{
    u32 CellCount = Parsed.MapWidth * Parsed.MapHeight;

    u32 MapSize = CellCount * sizeof(u8);
    u8 *Map = (u8 *)malloc(MapSize);
    u8 *TempMap = (u8 *)calloc(CellCount, sizeof(u8));

    u32 SavedMapSize = sizeof(map_stats) + MapSize;
    u32 SavedMapCapacity = 16;
    u8 *SavedMaps = (u8 *)malloc(SavedMapCapacity * SavedMapSize);

    for(u32 Index = 0;
        Index < CellCount;
        ++Index)
    {
        Map[Index] = Parsed.Map[Index];
    }

    u32 MinutesPassed = 0;
    u32 Period = 0;
    u32 PeriodStartMapIndex = 0;

    for(;
        MinutesPassed < MinuteCount;
        ++MinutesPassed)
    {
#if DEBUG_OUTPUT
        printf("After %u minutes\n", MinutesPassed);
        PrintMap(Parsed.MapWidth, Parsed.MapHeight, Map);
#endif
        if(MinutesPassed == SavedMapCapacity)
        {
            SavedMapCapacity *= 2;
            SavedMaps = (u8 *)realloc(SavedMaps, SavedMapCapacity * SavedMapSize);
        }
        map_stats *NewStats = (map_stats *)(SavedMaps + MinutesPassed * SavedMapSize);
        *NewStats = {};
        u8 *NewSavedMapCells = (u8 *)(NewStats + 1);
        for(u32 CellIndex = 0;
            CellIndex < CellCount;
            ++CellIndex)
        {
            u8 Cell = Map[CellIndex];
            if(Cell == Cell_Trees)
            {
                ++NewStats->TreeCount;
            }
            else if(Cell == Cell_Lumberyard)
            {
                ++NewStats->LumberyardCount;
            }
            NewSavedMapCells[CellIndex] = Cell;
        }

        if(MinutesPassed != 0)
        {
            for(u32 SavedMapIndex = 0;
                SavedMapIndex < (MinutesPassed - 1);
                ++SavedMapIndex)
            {
                map_stats *Stats = (map_stats *)(SavedMaps + SavedMapIndex * SavedMapSize);
                u8 *SavedMapCells = (u8 *)(Stats + 1);
                if((Stats->TreeCount == NewStats->TreeCount) &&
                   (Stats->LumberyardCount == NewStats->LumberyardCount))
                {
                    b32 Match = true;
                    for(u32 CellIndex = 0;
                        CellIndex < CellCount;
                        ++CellIndex)
                    {
                        if(SavedMapCells[CellIndex] != NewSavedMapCells[CellIndex])
                        {
                            Match = false;
                            break;
                        }
                    }
                    if(Match)
                    {
                        Period = MinutesPassed - SavedMapIndex;
                        PeriodStartMapIndex = SavedMapIndex;
                        break;
                    }
                }
            }
        }

        if(Period)
        {
            break;
        }

        SimulateOneMinute(Parsed.MapWidth, Parsed.MapHeight, Map, TempMap);

        u8 *Swap = Map;
        Map = TempMap;
        TempMap = Swap;
    }

    u32 TotalResourceValue = 0;

    u8 *EndMap;
    if(Period)
    {
        u64 TotalMinutesLeft = MinuteCount - MinutesPassed;
        u64 RepetitionCount = TotalMinutesLeft / Period;
        u64 TotalRepetitionMinutes = RepetitionCount * Period;
        u64 RemainderMinutes = TotalMinutesLeft - TotalRepetitionMinutes;
        map_stats *EndStats = (map_stats *)(SavedMaps + (PeriodStartMapIndex + RemainderMinutes) * SavedMapSize);
        EndMap = (u8 *)(EndStats + 1);
        TotalResourceValue = EndStats->TreeCount * EndStats->LumberyardCount;
    }
    else
    {
        EndMap = Map;
        TotalResourceValue = CalculateTotalResourceValue(CellCount, Map);
    }

#if DEBUG_OUTPUT
    PrintMap(Parsed.MapWidth, Parsed.MapHeight, EndMap);
#endif

    printf("%u\n", TotalResourceValue);

    free(SavedMaps);
    free(Map);
    free(TempMap);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        parsed_input Parsed = ParseInput(Input);
        Simulate(Parsed, 10);
        Simulate(Parsed, 1000000000);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
