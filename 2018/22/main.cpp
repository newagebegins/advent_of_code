#include "lib.h"
#include "main.h"

internal parsed_input
ParseInput(char *Input)
{
    parsed_input Result = {};
    parser Parser = {Input};
    SkipString(&Parser, "depth:");
    SkipWhitespace(&Parser);
    Result.Depth = ParseU32(&Parser);
    SkipWhitespace(&Parser);
    SkipString(&Parser, "target:");
    SkipWhitespace(&Parser);
    Result.TargetX = ParseU32(&Parser);
    SkipChar(&Parser, ',');
    Result.TargetY = ParseU32(&Parser);
    return(Result);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        parsed_input Parsed = ParseInput(Input);

        u32 MapWidth = Parsed.TargetX + 1;
        u32 MapHeight = Parsed.TargetY + 1;
        u32 Modulus = 20183;

        u32 *GeologicIndex = (u32 *)malloc(MapWidth * MapHeight * sizeof(u32));
        GeologicIndex[0] = 0;
        for(u32 X = 1;
            X < MapWidth;
            ++X)
        {
            GeologicIndex[X] = X*16807;
        }
        for(u32 Y = 1;
            Y < MapHeight;
            ++Y)
        {
            GeologicIndex[Y*MapWidth] = Y*48271;
        }
        for(u32 Y = 1;
            Y < MapHeight;
            ++Y)
        {
            for(u32 X = 1;
                X < MapWidth;
                ++X)
            {
                u32 LeftErosionLevel = (GeologicIndex[Y*MapWidth + (X-1)] + Parsed.Depth) % Modulus;
                u32 TopErosionLevel = (GeologicIndex[(Y-1)*MapWidth + X] + Parsed.Depth) % Modulus;
                Assert(LeftErosionLevel <= UINT_MAX/TopErosionLevel);
                u32 GI = LeftErosionLevel * TopErosionLevel;
                GeologicIndex[Y*MapWidth + X] = GI;
            }
        }
        GeologicIndex[Parsed.TargetY*MapWidth + Parsed.TargetX] = 0;

        u32 RiskLevel = 0;
        for(u32 Y = 0;
            Y < MapHeight;
            ++Y)
        {
            for(u32 X = 0;
                X < MapWidth;
                ++X)
            {
                u32 ErosionLevel = (GeologicIndex[Y*MapWidth + X] + Parsed.Depth) % Modulus;
                region_type Type = (region_type)(ErosionLevel % 3);
                RiskLevel += Type;
#if DEBUG_OUTPUT
                switch(Type)
                {
                    case Region_Rocky: { printf("."); break; }
                    case Region_Wet: { printf("="); break; }
                    case Region_Narrow: { printf("|"); break; }
                    InvalidDefaultCase;
                }
#endif
            }
#if DEBUG_OUTPUT
            printf("\n");
#endif
        }
        printf("%u\n", RiskLevel);

        free(GeologicIndex);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
