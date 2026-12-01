#include "lib.h"
#include "main.h"

inline u8
GetCell(map Map, s32 X, s32 Y)
{
    Assert((X >= 0) && (X < Map.Width));
    Assert((Y >= 0) && (Y < Map.Height));
    u8 Result = Map.Cells[Y*Map.Width + X];
    return(Result);
}

inline u8
GetCell(map Map, v2i P)
{
    u8 Result = GetCell(Map, P.X, P.Y);
    return(Result);
}

inline void
SetCell(map Map, s32 X, s32 Y, u8 Value)
{
    Assert((X >= 0) && (X < Map.Width));
    Assert((Y >= 0) && (Y < Map.Height));
    Map.Cells[Y*Map.Width + X] = Value;
}

inline void
SetCell(map Map, v2i P, u8 Value)
{
    SetCell(Map, P.X, P.Y, Value);
}

inline b32
IsTraversable(map Map, s32 X, s32 Y)
{
    u8 Cell = GetCell(Map, X, Y);
    b32 Result = ((Cell == Cell_Sand) || (Cell == Cell_WaterPath));
    return(Result);
}

inline b32
IsTraversable(map Map, v2i P)
{
    b32 Result = IsTraversable(Map, P.X, P.Y);
    return(Result);
}

#if DEBUG_OUTPUT
internal void
PrintMap(map Map)
{
    for(s32 Y = 0;
        Y < Map.Height;
        ++Y)
    {
        for(s32 X = 0;
            X < Map.Width;
            ++X)
        {
            char C = '.';
            switch(GetCell(Map, X, Y))
            {
                case Cell_Sand:
                {
                    // NOTE(slava): Do nothing
                } break;

                case Cell_Clay:
                {
                    C = '#';
                } break;

                case Cell_WaterPath:
                {
                    C = '|';
                } break;

                case Cell_WaterRest:
                {
                    C = '~';
                } break;

                InvalidDefaultCase;
            }
            printf("%c", C);
        }
        printf("\n");
    }
}
#else
#define PrintMap(...)
#endif

internal void
Solve(map Map, s32 SpringX)
{
    v2i Junctions[32];
    u32 JunctionCount = 0;

    {
        v2i P = {SpringX, 0};

        while(GetCell(Map, P) == Cell_Sand)
        {
            SetCell(Map, P, Cell_WaterPath);
            ++P.Y;
        }

        Assert(GetCell(Map, P) == Cell_Clay);
        Assert(P.Y != 0);
        --P.Y;

        Junctions[JunctionCount++] = P;
    }

    while(JunctionCount != 0)
    {
        v2i Junction = Junctions[--JunctionCount];

        if(IsTraversable(Map, Junction))
        {
            b32 HitWall[2] = {true, true};
            s32 DXs[2] = {-1, 1};

            for(u32 DXIndex = 0;
                DXIndex < ArrayCount(DXs);
                ++DXIndex)
            {
                v2i P = Junction;
                s32 DX = DXs[DXIndex];

                while(IsTraversable(Map, P.X + DX, P.Y))
                {
                    P.X += DX;
                    SetCell(Map, P, Cell_WaterPath);
                    if(IsTraversable(Map, P.X, P.Y + 1))
                    {
                        HitWall[DXIndex] = false;
                        ++P.Y;
                        while((P.Y < Map.Height) && IsTraversable(Map, P))
                        {
                            SetCell(Map, P, Cell_WaterPath);
                            ++P.Y;
                        }
                        if((P.Y < Map.Height) && !IsTraversable(Map, P))
                        {
                            --P.Y;
                            Assert(JunctionCount < ArrayCount(Junctions));
                            Junctions[JunctionCount++] = P;
                        }
                        break;
                    }
                    else
                    {
                        Assert(P.X != 0);
                        Assert(P.X != (Map.Width - 1));
                    }
                }
            }

            if(HitWall[0] && HitWall[1])
            {
                SetCell(Map, Junction, Cell_WaterRest);

                for(u32 DXIndex = 0;
                    DXIndex < ArrayCount(DXs);
                    ++DXIndex)
                {
                    s32 DX = DXs[DXIndex];
                    v2i P = {Junction.X + DX, Junction.Y};

                    while(GetCell(Map, P) == Cell_WaterPath)
                    {
                        SetCell(Map, P, Cell_WaterRest);
                        P.X += DX;
                    }
                }

                v2i NewJunction = {Junction.X, Junction.Y - 1};
                Assert(NewJunction.Y >= 0);
                Assert(IsTraversable(Map, NewJunction));
                SetCell(Map, NewJunction, Cell_WaterPath);
                Assert(JunctionCount < ArrayCount(Junctions));
                Junctions[JunctionCount++] = NewJunction;
            }
        }
    }

    u32 WaterCount = 0;
    u32 RestCount = 0;
    for(s32 Y = 0;
        Y < Map.Height;
        ++Y)
    {
        for(s32 X = 0;
            X < Map.Width;
            ++X)
        {
            u8 Cell = GetCell(Map, X, Y);
            if((Cell == Cell_WaterPath) || (Cell == Cell_WaterRest))
            {
                ++WaterCount;
                if(Cell == Cell_WaterRest)
                {
                    ++RestCount;
                }
            }
        }
    }

    PrintMap(Map);

    printf("%u\n", WaterCount);
    printf("%u\n", RestCount);
}

internal span
ParseSpan(parser *Parser)
{
    span Result;
    Result.IsHorizontal = (Parser->At[0] == 'y');
    ++Parser->At;
    SkipChar(Parser, '=');
    Result.X = ParseU32(Parser);
    SkipString(Parser, ", ");
    ++Parser->At;
    SkipChar(Parser, '=');
    Result.YSpan[0] = ParseU32(Parser);
    SkipString(Parser, "..");
    Result.YSpan[1] = ParseU32(Parser);
    return(Result);
}

internal parsed_input
ParseInput(char *Input)
{
    parsed_input Result = {};
    u32 SpanCount = CountLines(Input);
    span *Spans = (span *)malloc(SpanCount * sizeof(span));
    parser Parser = {Input};
    for(u32 SpanIndex = 0;
        SpanIndex < SpanCount;
        ++SpanIndex)
    {
        Spans[SpanIndex] = ParseSpan(&Parser);
        SkipWhitespace(&Parser);
    }

    s32 MinX = INT_MAX;
    s32 MinY = INT_MAX;
    s32 MaxX = INT_MIN;
    s32 MaxY = INT_MIN;

    for(u32 SpanIndex = 0;
        SpanIndex < SpanCount;
        ++SpanIndex)
    {
        span Span = Spans[SpanIndex];
        if(Span.IsHorizontal)
        {
            if(Span.Y < MinY)
            {
                MinY = Span.Y;
            }
            if(MaxY < Span.Y)
            {
                MaxY = Span.Y;
            }
            Assert(Span.XSpan[0] <= Span.XSpan[1]);
            if(Span.XSpan[0] < MinX)
            {
                MinX = Span.XSpan[0];
            }
            if(MaxX < Span.XSpan[1])
            {
                MaxX = Span.XSpan[1];
            }
        }
        else
        {
            if(Span.X < MinX)
            {
                MinX = Span.X;
            }
            if(MaxX < Span.X)
            {
                MaxX = Span.X;
            }
            Assert(Span.YSpan[0] <= Span.YSpan[1]);
            if(Span.YSpan[0] < MinY)
            {
                MinY = Span.YSpan[0];
            }
            if(MaxY < Span.YSpan[1])
            {
                MaxY = Span.YSpan[1];
            }
        }
    }

    s32 BaseX = MinX - 1;
    s32 BaseY = MinY;
    // NOTE(slava): Add 1 cell margin for water to fall
    Result.Map.Width = (MaxX - MinX + 1) + 2;
    Result.Map.Height = MaxY - MinY + 1;
    Result.Map.Cells = (u8 *)calloc(Result.Map.Width * Result.Map.Height, sizeof(u8));

    for(u32 SpanIndex = 0;
        SpanIndex < SpanCount;
        ++SpanIndex)
    {
        span Span = Spans[SpanIndex];
        if(Span.IsHorizontal)
        {
            for(s32 X = Span.XSpan[0];
                X <= Span.XSpan[1];
                ++X)
            {
                SetCell(Result.Map, X - BaseX, Span.Y - BaseY, Cell_Clay);
            }
        }
        else
        {
            for(s32 Y = Span.YSpan[0];
                Y <= Span.YSpan[1];
                ++Y)
            {
                SetCell(Result.Map, Span.X - BaseX, Y - BaseY, Cell_Clay);
            }
        }
    }

    Result.SpringX = 500 - BaseX;

    free(Spans);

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
        Solve(Parsed.Map, Parsed.SpringX);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
