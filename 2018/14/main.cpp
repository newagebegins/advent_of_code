#include "lib.h"

#define DEBUG_OUTPUT 0

#define TARGET_COUNT 10
#define ELF_COUNT 2

#if DEBUG_OUTPUT
internal void
PrintScores(u32 ScoreCount, u8 *Scores, u32 *ScoreAt)
{
    for(u32 ScoreIndex = 0;
        ScoreIndex < ScoreCount;
        ++ScoreIndex)
    {
        char Prefix = ' ';
        char Suffix = ' ';
        if(ScoreIndex == ScoreAt[0])
        {
            Prefix = '(';
            Suffix = ')';
        }
        else if(ScoreIndex == ScoreAt[1])
        {
            Prefix = '[';
            Suffix = ']';
        }
        printf("%c%u%c", Prefix, Scores[ScoreIndex], Suffix);
    }
    printf("\n");
}
#else
#define PrintScores(...)
#endif

internal void
SolvePart1(char *Input)
{
    u32 PrefixCount = ParseU32(Input);
    u32 MaxScoreCount = PrefixCount + TARGET_COUNT + 1;
    u8 *Scores = (u8 *)malloc(MaxScoreCount * sizeof(u8));
    u8 InitialScores[ELF_COUNT] = {3, 7};
    for(u32 ScoreIndex = 0;
        ScoreIndex < ELF_COUNT;
        ++ScoreIndex)
    {
        Scores[ScoreIndex] = InitialScores[ScoreIndex];
    }
    u32 ScoreCount = ELF_COUNT;
    u32 ScoreAt[ELF_COUNT];
    for(u32 ElfIndex = 0;
        ElfIndex < ELF_COUNT;
        ++ElfIndex)
    {
        ScoreAt[ElfIndex] = ElfIndex;
    }
    PrintScores(ScoreCount, Scores, ScoreAt);
    while(ScoreCount < (PrefixCount + TARGET_COUNT))
    {
        u8 Sum = 0;
        for(u32 ElfIndex = 0;
            ElfIndex < ELF_COUNT;
            ++ElfIndex)
        {
            Sum += Scores[ScoreAt[ElfIndex]];
        }
        if(Sum < 10)
        {
            Scores[ScoreCount++] = Sum;
        }
        else
        {
            Scores[ScoreCount++] = Sum / 10;
            Scores[ScoreCount++] = Sum % 10;
        }
        for(u32 ElfIndex = 0;
            ElfIndex < ELF_COUNT;
            ++ElfIndex)
        {
            ScoreAt[ElfIndex] = (ScoreAt[ElfIndex] + 1 + Scores[ScoreAt[ElfIndex]]) % ScoreCount;
        }
        PrintScores(ScoreCount, Scores, ScoreAt);
    }
    for(u32 ScoreIndex = PrefixCount;
        ScoreIndex < (PrefixCount + TARGET_COUNT);
        ++ScoreIndex)
    {
        printf("%u", Scores[ScoreIndex]);
    }
    printf("\n");
    free(Scores);
}

internal void
SolvePart2(char *Input)
{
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

    u32 MaxScoreCount = 2;
    u8 *Scores = (u8 *)malloc(MaxScoreCount * sizeof(u8));
    u8 InitialScores[ELF_COUNT] = {3, 7};
    for(u32 ScoreIndex = 0;
        ScoreIndex < ELF_COUNT;
        ++ScoreIndex)
    {
        Scores[ScoreIndex] = InitialScores[ScoreIndex];
    }
    u32 ScoreCount = ELF_COUNT;
    u32 ScoreAt[ELF_COUNT];
    for(u32 ElfIndex = 0;
        ElfIndex < ELF_COUNT;
        ++ElfIndex)
    {
        ScoreAt[ElfIndex] = ElfIndex;
    }
    PrintScores(ScoreCount, Scores, ScoreAt);
    u32 MatchedPrefixCount = 0;
    u32 MatchedPrefixStart = ScoreCount;
    while(MatchedPrefixCount < SearchedSequenceCount)
    {
        u8 Sum = 0;
        for(u32 ElfIndex = 0;
            ElfIndex < ELF_COUNT;
            ++ElfIndex)
        {
            Sum += Scores[ScoreAt[ElfIndex]];
        }
        if(MaxScoreCount < (ScoreCount + 2))
        {
            MaxScoreCount *= 2;
            Scores = (u8 *)realloc(Scores, MaxScoreCount * sizeof(u8));
        }
        s32 AddedCount;
        if(Sum < 10)
        {
            Scores[ScoreCount++] = Sum;
            AddedCount = 1;
        }
        else
        {
            Scores[ScoreCount++] = Sum / 10;
            Scores[ScoreCount++] = Sum % 10;
            AddedCount = 2;
        }
        for(s32 Offset = -AddedCount;
            (Offset < 0) && (MatchedPrefixCount < SearchedSequenceCount);
            )
        {
            if(Scores[ScoreCount + Offset] == SearchedSequence[MatchedPrefixCount])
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
                MatchedPrefixStart = ScoreCount + Offset;
            }
        }
        for(u32 ElfIndex = 0;
            ElfIndex < ELF_COUNT;
            ++ElfIndex)
        {
            ScoreAt[ElfIndex] = (ScoreAt[ElfIndex] + 1 + Scores[ScoreAt[ElfIndex]]) % ScoreCount;
        }
        PrintScores(ScoreCount, Scores, ScoreAt);
    }
    printf("%u\n", MatchedPrefixStart);

    free(Scores);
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
