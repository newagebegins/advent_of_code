#include "lib.h"
#include "queue.h"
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

internal void
PrintMap(u32 MapWidth, u8 *RegionTypes, u32 TargetX, u32 TargetY)
{
    for(u32 Y = 0;
        Y <= TargetY;
        ++Y)
    {
        for(u32 X = 0;
            X <= TargetX;
            ++X)
        {
            region_type Type = (region_type)RegionTypes[Y*MapWidth + X];
            printf("%c", RegionChars[Type]);
        }
        printf("\n");
    }
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        memory_arena Arena;
        memory_index ArenaSize = Megabytes(512);
        void *ArenaBase = malloc(ArenaSize);
        InitializeArena(&Arena, ArenaSize, ArenaBase);

        parsed_input Parsed = ParseInput(Input);

        Assert(Parsed.TargetX <= Parsed.TargetY);
        u32 MapWidth = (Parsed.TargetY + 1)*2;
        u32 MapHeight = (Parsed.TargetY + 1)*2;
        u32 MapArea = MapWidth * MapHeight;
        u32 Modulus = 20183;

        u32 *GeologicIndices = PushArray(&Arena, MapArea, u32);
        GeologicIndices[0] = 0;
        for(u32 X = 1;
            X < MapWidth;
            ++X)
        {
            GeologicIndices[X] = X*16807;
        }
        for(u32 Y = 1;
            Y < MapHeight;
            ++Y)
        {
            GeologicIndices[Y*MapWidth] = Y*48271;
        }
        for(u32 Y = 1;
            Y < MapHeight;
            ++Y)
        {
            for(u32 X = 1;
                X < MapWidth;
                ++X)
            {
                u32 LeftErosionLevel = (GeologicIndices[Y*MapWidth + (X-1)] + Parsed.Depth) % Modulus;
                u32 TopErosionLevel = (GeologicIndices[(Y-1)*MapWidth + X] + Parsed.Depth) % Modulus;
                u32 GI = LeftErosionLevel * TopErosionLevel;
                GeologicIndices[Y*MapWidth + X] = GI;
            }
        }
        GeologicIndices[Parsed.TargetY*MapWidth + Parsed.TargetX] = 0;

        u8 *RegionTypes = PushArray(&Arena, MapArea, u8);
        for(u32 Y = 0;
            Y < MapHeight;
            ++Y)
        {
            for(u32 X = 0;
                X < MapWidth;
                ++X)
            {
                u32 ErosionLevel = (GeologicIndices[Y*MapWidth + X] + Parsed.Depth) % Modulus;
                RegionTypes[Y*MapWidth + X] = ErosionLevel % 3;
            }
        }

        //PrintMap(MapWidth, RegionTypes, Parsed.TargetX, Parsed.TargetY);

        u32 RiskLevel = 0;
        for(u32 Y = 0;
            Y <= Parsed.TargetY;
            ++Y)
        {
            for(u32 X = 0;
                X <= Parsed.TargetX;
                ++X)
            {
                region_type Type = (region_type)RegionTypes[Y*MapWidth + X];
                RiskLevel += Type;
            }
        }
        printf("%u\n", RiskLevel);

        s32 Directions[4][2] =
        {
            {1,0},
            {0,-1},
            {-1,0},
            {0,1},
        };

        tool ValidToolsByRegion[][2] =
        {
            {Tool_Torch, Tool_ClimbingGear},
            {Tool_Neither, Tool_ClimbingGear},
            {Tool_Neither, Tool_Torch},
        };

        u32 *Times[Tool_Count];
        for(u32 ToolIndex = 0;
            ToolIndex < ArrayCount(Times);
            ++ToolIndex)
        {
            Times[ToolIndex] = PushArray(&Arena, MapArea, u32);
            for(u32 MapOffset = 0;
                MapOffset < MapArea;
                ++MapOffset)
            {
                Times[ToolIndex][MapOffset] = UINT_MAX;
            }
        }
        Times[Tool_Torch][0] = 0;

        queue SnapshotQueue = CreateQueue(&Arena, 1048576, sizeof(snapshot));
        snapshot StartSnapshot = {0, 0, 0, Tool_Torch};
        Enqueue(&SnapshotQueue, &StartSnapshot);

        u32 TargetMapOffset = Parsed.TargetY*MapWidth + Parsed.TargetX;
        u32 TargetTimePassed = UINT_MAX;
        u32 MoveDuration = 1;
        u32 ToolSwitchDuration = 7;

        while(!IsEmpty(&SnapshotQueue))
        {
            snapshot Snapshot;
            Dequeue(&SnapshotQueue, &Snapshot);

            u32 CurrentMapOffset = Snapshot.Y*MapWidth + Snapshot.X;
            region_type CurrentRegion = (region_type)RegionTypes[CurrentMapOffset];

            for(u32 DirectionIndex = 0;
                DirectionIndex < ArrayCount(Directions);
                ++DirectionIndex)
            {
                s32 NewX = Snapshot.X + Directions[DirectionIndex][0];
                s32 NewY = Snapshot.Y + Directions[DirectionIndex][1];
                if((NewX >= 0) && (NewY >= 0))
                {
                    Assert((u32)NewX < MapWidth);
                    Assert((u32)NewY < MapHeight);
                    u32 NewMapOffset = NewY*MapWidth + NewX;
                    region_type NewRegion = (region_type)RegionTypes[NewMapOffset];

                    b32 CanMoveWithEquippedTool = false;
                    for(u32 ToolIndex = 0;
                        ToolIndex < ArrayCount(ValidToolsByRegion[0]);
                        ++ToolIndex)
                    {
                        if(ValidToolsByRegion[NewRegion][ToolIndex] == Snapshot.EquippedTool)
                        {
                            CanMoveWithEquippedTool = true;
                            break;
                        }
                    }

                    u32 NewTimePassed = Snapshot.TimePassed + MoveDuration;
                    tool NewTool = Snapshot.EquippedTool;
                    if(!CanMoveWithEquippedTool)
                    {
                        NewTimePassed += ToolSwitchDuration;
                        for(u32 ToolIndex = 0;
                            ToolIndex < ArrayCount(ValidToolsByRegion[0]);
                            ++ToolIndex)
                        {
                            if(ValidToolsByRegion[CurrentRegion][ToolIndex] != Snapshot.EquippedTool)
                            {
                                NewTool = ValidToolsByRegion[CurrentRegion][ToolIndex];
                                break;
                            }
                        }
                    }

                    if((NewTimePassed < Times[NewTool][NewMapOffset]) &&
                       (NewTimePassed < TargetTimePassed))
                    {
                        if(NewMapOffset == TargetMapOffset)
                        {
                            if(NewTool != Tool_Torch)
                            {
                                NewTimePassed += ToolSwitchDuration;
                            }
                            if(NewTimePassed < TargetTimePassed)
                            {
                                TargetTimePassed = NewTimePassed;
                            }
                        }
                        else
                        {
                            snapshot NewSnapshot = {(u32)NewX, (u32)NewY, NewTimePassed, NewTool};
                            Enqueue(&SnapshotQueue, &NewSnapshot);
                        }
                        Times[NewTool][NewMapOffset] = NewTimePassed;
                    }
                }
            }
        }

        printf("%u\n", TargetTimePassed);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
