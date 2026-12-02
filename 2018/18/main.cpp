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
};

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        parsed_input Parsed = ParseInput(Input);
        u32 CellCount = Parsed.MapWidth * Parsed.MapHeight;

        u8 *Map = Parsed.Map;
        u8 *TempMap = (u8 *)calloc(CellCount, sizeof(u8));

        for(u32 Minute = 0;
            Minute < 10;
            ++Minute)
        {
            SimulateOneMinute(Parsed.MapWidth, Parsed.MapHeight, Map, TempMap);

            u8 *Swap = Map;
            Map = TempMap;
            TempMap = Swap;
        }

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
        u32 TotalResourceValue = TreeCount * LumberyardCount;
        printf("%u\n", TotalResourceValue);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
