#include "lib.h"
#include "main.h"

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

inline s32
FindBlockPower(s32 LeftX, s32 TopY, s32 Width, s32 Height, s32 GridSerialNumber)
{
    s32 Result = 0;
    for(s32 Y = TopY;
        Y < (TopY + Height);
        ++Y)
    {
        for(s32 X = LeftX;
            X < (LeftX + Width);
            ++X)
        {
            Result += FindCellPower(X, Y, GridSerialNumber);
        }
    }
    return(Result);
}

internal void
SolvePart1(s32 GridSerialNumber)
{
    s32 GridWidth = 300;
    s32 GridHeight = 300;
    s32 BlockWidth = 3;
    s32 BlockHeight = 3;

    s32 MaxBlockPower = INT_MIN;
    s32 FoundLeftX = 0;
    s32 FoundTopY = 0;

    for(s32 TopY = 1;
        (TopY + BlockHeight - 1) <= GridHeight;
        ++TopY)
    {
        for(s32 LeftX = 1;
            (LeftX + BlockWidth - 1) <= GridWidth;
            ++LeftX)
        {
            s32 BlockPower = FindBlockPower(LeftX, TopY, BlockWidth, BlockHeight, GridSerialNumber);
            if(MaxBlockPower < BlockPower)
            {
                MaxBlockPower = BlockPower;
                FoundTopY = TopY;
                FoundLeftX = LeftX;
            }
        }
    }

    printf("%d,%d\n", FoundLeftX, FoundTopY);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        s32 GridSerialNumber = ParseS32(Input);
        SolvePart1(GridSerialNumber);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
