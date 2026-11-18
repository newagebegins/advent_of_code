#include "lib.h"

#define DEBUG_OUTPUT 0

struct pots
{
    u8 HasPlant[512];
};

#define GROUP_SIZE 5

struct conversion
{
    u8 Input[GROUP_SIZE];
    u8 Output;
};

#define CONVERSION_COUNT 32

struct parsed_input
{
    u32 InitialStateLength;
    u8 *InitialState;
    conversion Conversions[CONVERSION_COUNT];
};

inline u8
ParsePlant(parser *Parser)
{
    u8 Result;
    if(Parser->At[0] == '#')
    {
        Result = 1;
    }
    else
    {
        Assert(Parser->At[0] == '.');
        Result = 0;
    }
    ++Parser->At;
    return(Result);
}

internal conversion
ParseConversion(parser *Parser)
{
    conversion Result;
    for(u32 Index = 0;
        Index < GROUP_SIZE;
        ++Index)
    {
        Result.Input[Index] = ParsePlant(Parser);
    }
    SkipString(Parser, " => ");
    Result.Output = ParsePlant(Parser);
    return(Result);
}

internal parsed_input
ParseInput(char *Input)
{
    parsed_input Result = {};
    parser Parser;
    Parser.At = Input;
    SkipString(&Parser, "initial state: ");
    str InitialState = ParseWord(&Parser);
    Result.InitialStateLength = InitialState.Length;
    Result.InitialState = (u8 *)malloc(InitialState.Length * sizeof(u8));
    for(u32 Index = 0;
        Index < InitialState.Length;
        ++Index)
    {
        Result.InitialState[Index] = (InitialState.Chars[Index] == '#') ? 1 : 0;
    }
    SkipWhitespace(&Parser);
    u32 ConversionIndex = 0;
    while(Parser.At[0])
    {
        Assert(ConversionIndex < CONVERSION_COUNT);
        Result.Conversions[ConversionIndex++] = ParseConversion(&Parser);
        SkipWhitespace(&Parser);
    }
    return(Result);
}

internal void
AdvanceGeneration(pots *InputPots, pots *OutputPots, conversion *Conversions)
{
    for(u32 PotIndex = 0;
        (PotIndex + GROUP_SIZE - 1) < ArrayCount(InputPots->HasPlant);
        ++PotIndex)
    {
        u8 Output = 0;
        for(u32 ConversionIndex = 0;
            ConversionIndex < CONVERSION_COUNT;
            ++ConversionIndex)
        {
            conversion *Conversion = Conversions + ConversionIndex;
            b32 Matched = true;
            for(u32 Offset = 0;
                Offset < GROUP_SIZE;
                ++Offset)
            {
                if(InputPots->HasPlant[PotIndex + Offset] != Conversion->Input[Offset])
                {
                    Matched = false;
                    break;
                }
            }
            if(Matched)
            {
                Output = Conversion->Output;
                break;
            }
        }
        OutputPots->HasPlant[PotIndex + 2] = Output;
    }
}

internal void
PrintPots(s64 Iteration, pots *Pots)
{
    printf("%I64u: ", Iteration);
    for(u32 PotIndex = 0;
        PotIndex < ArrayCount(Pots->HasPlant);
        ++PotIndex)
    {
        if(Pots->HasPlant[PotIndex])
        {
            printf("#");
        }
        else
        {
            printf(".");
        }
    }
    printf("\n");
}

struct identical_with_offset_result
{
    b32 Success;
    s32 Offset;
};

struct non_empty_indices
{
    s32 First;
    s32 Last;
};

inline non_empty_indices
GetNonEmptyIndices(pots *Pots)
{
    non_empty_indices Result = {};
    for(s32 Index = 0;
        Index < ArrayCount(Pots->HasPlant);
        ++Index)
    {
        if(Pots->HasPlant[Index])
        {
            Result.First = Index;
            break;
        }
    }
    for(s32 Index = ArrayCount(Pots->HasPlant) - 1;
        Index >= 0;
        --Index)
    {
        if(Pots->HasPlant[Index])
        {
            Result.Last = Index;
            break;
        }
    }
    return(Result);
}

internal identical_with_offset_result
IdenticalWithOffset(pots *CurrentPots, pots *NextPots)
{
    identical_with_offset_result Result = {};

    non_empty_indices CurrentNonEmptyIndices = GetNonEmptyIndices(CurrentPots);
    non_empty_indices NextNonEmptyIndices = GetNonEmptyIndices(NextPots);

    s32 FirstOffset = NextNonEmptyIndices.First - CurrentNonEmptyIndices.First;
    s32 LastOffset = NextNonEmptyIndices.Last - CurrentNonEmptyIndices.Last;

    if(FirstOffset == LastOffset)
    {
        Result.Success = true;
        Result.Offset = FirstOffset;

        for(s32 Index = CurrentNonEmptyIndices.First;
            Index < CurrentNonEmptyIndices.Last;
            ++Index)
        {
            if(CurrentPots->HasPlant[Index] != NextPots->HasPlant[Index + FirstOffset])
            {
                Result.Success = false;
                break;
            }
        }
    }

    return(Result);
}

internal void
Solve(parsed_input ParsedInput, s64 GenerationCount)
{
    pots *PotsStorage = (pots *)calloc(2, sizeof(pots));

    pots *CurrentPots = PotsStorage + 0;
    pots *NextPots = PotsStorage + 1;

    s32 OriginPotIndex = ArrayCount(CurrentPots->HasPlant) / 2;

    for(u32 Index = 0;
        Index < ParsedInput.InitialStateLength;
        ++Index)
    {
        u32 PotIndex = OriginPotIndex + Index;
        CurrentPots->HasPlant[PotIndex] = ParsedInput.InitialState[Index];
    }


#if DEBUG_OUTPUT
    printf("   ");
    for(s32 Index = 0;
        Index < ArrayCount(CurrentPots->HasPlant);
        ++Index)
    {
        if(Index >= OriginPotIndex)
        {
            s32 N = Index - OriginPotIndex;
            if(N % 10 == 0)
            {
                printf("%d", N/10);
            }
            else
            {
                printf(" ");
            }
        }
        else
        {
            printf(" ");
        }
    }
    printf("\n");
    PrintPots(0, CurrentPots);
#endif

    identical_with_offset_result IdenticalCheckResult = {};
    s64 GenerationIndex = 0;

    for(;
        (GenerationIndex < GenerationCount) && !IdenticalCheckResult.Success;
        ++GenerationIndex)
    {
        *NextPots = {};
        AdvanceGeneration(CurrentPots, NextPots, ParsedInput.Conversions);
#if DEBUG_OUTPUT
        PrintPots(GenerationIndex + 1, NextPots);
#endif

        IdenticalCheckResult = IdenticalWithOffset(CurrentPots, NextPots);

        pots *SwapPots = CurrentPots;
        CurrentPots = NextPots;
        NextPots = SwapPots;
    }

    s64 Offset = 0;
    if(GenerationIndex < GenerationCount)
    {
        Offset = (GenerationCount - GenerationIndex) * IdenticalCheckResult.Offset;
    }

    s64 Sum = 0;
    for(s64 PotIndex = 0;
        PotIndex < ArrayCount(CurrentPots->HasPlant);
        ++PotIndex)
    {
        if(CurrentPots->HasPlant[PotIndex])
        {
            s64 PotNumber = PotIndex - OriginPotIndex;
            Sum += (PotNumber + Offset);
        }
    }
    printf("%I64d\n", Sum);

    free(PotsStorage);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        parsed_input ParsedInput = ParseInput(Input);
        Solve(ParsedInput, 20);
        Solve(ParsedInput, 50000000000);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
