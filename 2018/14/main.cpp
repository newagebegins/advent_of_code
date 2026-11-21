#include "lib.h"
#include "main.h"

#define DEBUG_OUTPUT 0

#if DEBUG_OUTPUT
internal void
PrintState(state *State)
{
    for(u32 ScoreIndex = 0;
        ScoreIndex < State->ScoreCount;
        ++ScoreIndex)
    {
        char Prefix = ' ';
        char Suffix = ' ';
        if(ScoreIndex == State->ScoreAt[0])
        {
            Prefix = '(';
            Suffix = ')';
        }
        else if(ScoreIndex == State->ScoreAt[1])
        {
            Prefix = '[';
            Suffix = ']';
        }
        printf("%c%u%c", Prefix, State->Scores[ScoreIndex], Suffix);
    }
    printf("\n");
}
#else
#define PrintState(...)
#endif

internal state
CreateState()
{
    state State = {};
    State.MaxScoreCount = 128;
    State.Scores = (u8 *)malloc(State.MaxScoreCount * sizeof(u8));
    u8 InitialScores[ELF_COUNT] = {3, 7};
    for(u32 ScoreIndex = 0;
        ScoreIndex < ELF_COUNT;
        ++ScoreIndex)
    {
        State.Scores[ScoreIndex] = InitialScores[ScoreIndex];
    }
    State.ScoreCount = ELF_COUNT;
    for(u32 ElfIndex = 0;
        ElfIndex < ELF_COUNT;
        ++ElfIndex)
    {
        State.ScoreAt[ElfIndex] = ElfIndex;
    }

    return(State);
}

internal void
FreeState(state *State)
{
    free(State->Scores);
    State->Scores = 0;
}

internal s32
AddRecipes(state *State)
{
    u8 Sum = 0;
    for(u32 ElfIndex = 0;
        ElfIndex < ELF_COUNT;
        ++ElfIndex)
    {
        Sum += State->Scores[State->ScoreAt[ElfIndex]];
    }
    if(State->MaxScoreCount < (State->ScoreCount + 2))
    {
        State->MaxScoreCount *= 2;
        State->Scores = (u8 *)realloc(State->Scores, State->MaxScoreCount * sizeof(u8));
    }
    s32 AddedCount;
    if(Sum < 10)
    {
        State->Scores[State->ScoreCount++] = Sum;
        AddedCount = 1;
    }
    else
    {
        State->Scores[State->ScoreCount++] = Sum / 10;
        State->Scores[State->ScoreCount++] = Sum % 10;
        AddedCount = 2;
    }
    for(u32 ElfIndex = 0;
        ElfIndex < ELF_COUNT;
        ++ElfIndex)
    {
        State->ScoreAt[ElfIndex] = (State->ScoreAt[ElfIndex] + 1 + State->Scores[State->ScoreAt[ElfIndex]]) % State->ScoreCount;
    }
    return(AddedCount);
}

internal void
SolvePart1(char *Input)
{
    state State = CreateState();
    u32 PrefixCount = ParseU32(Input);
    u32 TargetCount = 10;
    PrintState(&State);
    while(State.ScoreCount < (PrefixCount + TargetCount))
    {
        AddRecipes(&State);
        PrintState(State);
    }
    for(u32 ScoreIndex = PrefixCount;
        ScoreIndex < (PrefixCount + TargetCount);
        ++ScoreIndex)
    {
        printf("%u", State.Scores[ScoreIndex]);
    }
    printf("\n");
    FreeState(&State);
}

internal void
SolvePart2(char *Input)
{
    state State = CreateState();
    char *OnePastLastDigit = Input;
    while(IsDigit(*OnePastLastDigit))
    {
        ++OnePastLastDigit;
    }
    u32 SearchedSequenceCount = (u32)(OnePastLastDigit - Input);

    u8 *SearchedSequence = (u8 *)malloc(SearchedSequenceCount * sizeof(u8));
    for(u32 DigitIndex = 0;
        DigitIndex < SearchedSequenceCount;
        ++DigitIndex)
    {
        SearchedSequence[DigitIndex] = Input[DigitIndex] - '0';
    }

    PrintState(&State);
    u32 MatchedPrefixCount = 0;
    u32 MatchedPrefixStart = State.ScoreCount;

    while(MatchedPrefixCount < SearchedSequenceCount)
    {
        s32 AddedCount = AddRecipes(&State);
        PrintState(State);
        for(s32 Offset = -AddedCount;
            (Offset < 0) && (MatchedPrefixCount < SearchedSequenceCount);
            )
        {
            if(State.Scores[State.ScoreCount + Offset] == SearchedSequence[MatchedPrefixCount])
            {
                ++MatchedPrefixCount;
                ++Offset;
            }
            else
            {
                if(MatchedPrefixCount == 0)
                {
                    ++Offset;
                }
                else
                {
                    MatchedPrefixCount = 0;
                }
                MatchedPrefixStart = State.ScoreCount + Offset;
            }
        }
    }
    printf("%u\n", MatchedPrefixStart);

    FreeState(&State);
    free(SearchedSequence);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        SolvePart1(Input);
        SolvePart2(Input);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
