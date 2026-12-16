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
ParseInput(memory_arena *Arena, char *Input)
{
    nanobots Result = {};
    Result.Count = CountLines(Input);
    Result.Data = PushArray(Arena, Result.Count, nanobot);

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

internal void
SolvePart1(nanobots Nanobots)
{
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

inline b32
SignalsOverlap(nanobot A, nanobot B)
{
    b32 Result = (ManhattanDistance(A.P, B.P) <= (A.r + B.r));
    return(Result);
}

internal void
SolvePart2(memory_arena *Arena, nanobots Nanobots)
{
    u32 MaxEdgeCount = Nanobots.Count*Nanobots.Count;
    graph_edge *Edges = PushArray(Arena, MaxEdgeCount, graph_edge);
    u32 EdgeCount = 0;

    for(u32 BotIndex = 0;
        (BotIndex + 1) < Nanobots.Count;
        ++BotIndex)
    {
        nanobot Bot = Nanobots.Data[BotIndex];
        for(u32 OtherBotIndex = BotIndex + 1;
            OtherBotIndex < Nanobots.Count;
            ++OtherBotIndex)
        {
            nanobot OtherBot = Nanobots.Data[OtherBotIndex];
            if(SignalsOverlap(Bot, OtherBot))
            {
                Assert(EdgeCount < MaxEdgeCount);
                Edges[EdgeCount++] = {BotIndex, OtherBotIndex};
            }
        }
    }
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        memory_index ArenaSize = Megabytes(32);
        void *ArenaBase = malloc(ArenaSize);
        memory_arena Arena;
        InitializeArena(&Arena, ArenaSize, ArenaBase);

        nanobots Nanobots = ParseInput(&Arena, Input);
        SolvePart1(Nanobots);
        SolvePart2(&Arena, Nanobots);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
