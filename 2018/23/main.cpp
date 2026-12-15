#include "lib.h"
#include "main.h"

inline s32
ManhattanDistance(v3i A, v3i B)
{
    s32 Result = (AbsoluteValue(A.x - B.x) +
                  AbsoluteValue(A.y - B.y) +
                  AbsoluteValue(A.z - B.z));
    return(Result);
}

inline v3i
ParseV3I(parser *Parser)
{
    v3i Result;
    SkipChar(Parser, '<');
    Result.x = ParseS32(Parser);
    SkipChar(Parser, ',');
    Result.y = ParseS32(Parser);
    SkipChar(Parser, ',');
    Result.z = ParseS32(Parser);
    SkipChar(Parser, '>');
    return(Result);
}

inline nanobot
ParseNanobot(parser *Parser)
{
    nanobot Result;
    SkipString(Parser, "pos=");
    Result.P = ParseV3I(Parser);
    SkipString(Parser, ", r=");
    Result.r = ParseS32(Parser);
    Assert(Result.r >= 0);
    return(Result);
}

internal nanobots
ParseInput(char *Input)
{
    nanobots Result = {};
    Result.Count = CountLines(Input);
    Result.Data = (nanobot *)malloc(Result.Count * sizeof(nanobot));

    parser Parser = {Input};

    for(u32 NanobotIndex = 0;
        NanobotIndex < Result.Count;
        ++NanobotIndex)
    {
        Result.Data[NanobotIndex] = ParseNanobot(&Parser);
        SkipWhitespace(&Parser);
    }

    return(Result);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        nanobots Nanobots = ParseInput(Input);

        s32 MaxR = 0;
        u32 NanobotWithMaxRIndex = 0;
        for(u32 NanobotIndex = 0;
            NanobotIndex < Nanobots.Count;
            ++NanobotIndex)
        {
            if(MaxR < Nanobots.Data[NanobotIndex].r)
            {
                MaxR = Nanobots.Data[NanobotIndex].r;
                NanobotWithMaxRIndex = NanobotIndex;
            }
        }

        u32 InRangeCount = 0;
        nanobot NanobotWithMaxR = Nanobots.Data[NanobotWithMaxRIndex];
        for(u32 NanobotIndex = 0;
            NanobotIndex < Nanobots.Count;
            ++NanobotIndex)
        {
            InRangeCount += (ManhattanDistance(NanobotWithMaxR.P, Nanobots.Data[NanobotIndex].P) <= NanobotWithMaxR.r);
        }
        printf("%u\n", InRangeCount);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
