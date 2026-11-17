#include "lib.h"

struct pots
{
    u8 HasPlant[256];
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
PrintPots(u32 Iteration, pots *Pots)
{
    printf("%u: ", Iteration);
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

internal void
SolvePart1(parsed_input ParsedInput)
{
    pots *Pots = (pots *)calloc(1, sizeof(pots));
    pots *TempPots = (pots *)calloc(1, sizeof(pots));

    s32 OriginPotIndex = ArrayCount(Pots->HasPlant) / 2;

    for(u32 Index = 0;
        Index < ParsedInput.InitialStateLength;
        ++Index)
    {
        u32 PotIndex = OriginPotIndex + Index;
        Pots->HasPlant[PotIndex] = ParsedInput.InitialState[Index];
    }

    pots *InputPots = Pots;
    pots *OutputPots = TempPots;

#if 0
    printf("   ");
    for(s32 Index = 0;
        Index < ArrayCount(Pots->HasPlant);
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
    PrintPots(0, Pots);
#endif

    for(u32 GenerationIndex = 0;
        GenerationIndex < 20;
        ++GenerationIndex)
    {
        *OutputPots = {};
        AdvanceGeneration(InputPots, OutputPots, ParsedInput.Conversions);
#if 0
        PrintPots(GenerationIndex + 1, OutputPots);
#endif

        pots *SwapPots = InputPots;
        InputPots = OutputPots;
        OutputPots = SwapPots;
    }

    Assert(Pots == InputPots);

    s32 Sum = 0;
    for(s32 PotIndex = 0;
        PotIndex < ArrayCount(Pots->HasPlant);
        ++PotIndex)
    {
        if(Pots->HasPlant[PotIndex])
        {
            s32 PotNumber = PotIndex - OriginPotIndex;
            Sum += PotNumber;
        }
    }
    printf("%d\n", Sum);

    free(TempPots);
    free(Pots);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        parsed_input ParsedInput = ParseInput(Input);
        SolvePart1(ParsedInput);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
