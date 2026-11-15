#include "lib.h"
#include "main.h"

#define GRID_SIZE 300
#define GRID_ONE_PAST_MAX_COORD (GRID_SIZE + 1)

struct grid
{
    s32 Power[GRID_ONE_PAST_MAX_COORD][GRID_ONE_PAST_MAX_COORD];
};

inline s32
FindCellPower(s32 X, s32 Y, s32 GridSerialNumber)
{
    s32 RackID = X + 10;
    s32 PowerLevel = RackID*Y;
    PowerLevel += GridSerialNumber;
    PowerLevel *= RackID;
    PowerLevel = (PowerLevel / 100) % 10;
    PowerLevel -= 5;
    return(PowerLevel);
}

internal void
FillGrid(grid *Grid, s32 GridSerialNumber)
{
    for(s32 Y = 1;
        Y < GRID_ONE_PAST_MAX_COORD;
        ++Y)
    {
        for(s32 X = 1;
            X < GRID_ONE_PAST_MAX_COORD;
            ++X)
        {
            Grid->Power[Y][X] = FindCellPower(X, Y, GridSerialNumber);
        }
    }
}

inline s32
FindBlockPower(grid *Grid, s32 LeftX, s32 TopY, s32 Size)
{
    s32 Result = 0;
    for(s32 Y = TopY;
        Y < (TopY + Size);
        ++Y)
    {
        for(s32 X = LeftX;
            X < (LeftX + Size);
            ++X)
        {
            Result += Grid->Power[Y][X];
        }
    }
    return(Result);
}

struct find_block_result
{
    s32 X, Y, Power;
};

internal find_block_result
FindBlockWithMaxPower(grid *Grid, s32 BlockSize)
{
    find_block_result Result = {};
    s32 GridSize = 300;
    Result.Power = INT_MIN;

    for(s32 TopY = 1;
        (TopY + BlockSize - 1) <= GridSize;
        ++TopY)
    {
        for(s32 LeftX = 1;
            (LeftX + BlockSize - 1) <= GridSize;
            ++LeftX)
        {
            s32 BlockPower = FindBlockPower(Grid, LeftX, TopY, BlockSize);
            if(Result.Power < BlockPower)
            {
                Result.Power = BlockPower;
                Result.X = LeftX;
                Result.Y = TopY;
            }
        }
    }

    return(Result);
}

internal void
SolvePart1(grid *Grid)
{
    find_block_result R = FindBlockWithMaxPower(Grid, 3);
    printf("%d,%d\n", R.X, R.Y);
}

internal void
SolvePart2(grid *Grid)
{
    find_block_result Found = {};
    Found.Power = INT_MIN;
    s32 FoundSize = 0;

    for(s32 BlockSize = 3;
        BlockSize <= 300;
        ++BlockSize)
    {
        find_block_result R = FindBlockWithMaxPower(Grid, BlockSize);
        if(Found.Power < R.Power)
        {
            Found = R;
            FoundSize = BlockSize;
        }
    }
    printf("%d,%d,%d\n", Found.X, Found.Y, FoundSize);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        s32 GridSerialNumber = ParseS32(Input);
        static grid Grid;
        FillGrid(&Grid, GridSerialNumber);
        SolvePart1(&Grid);
        SolvePart2(&Grid);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
