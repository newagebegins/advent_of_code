#include "lib.h"
#include "main.h"

#define DEBUG_OUTPUT 0

global_variable mat2i TurnLeft =
{
    0,  1,
   -1,  0,
};

global_variable mat2i GoStraight =
{
    1,  0,
    0,  1,
};

global_variable mat2i TurnRight =
{
    0, -1,
    1,  0,
};

global_variable mat2i TurnMatrices[] =
{
    TurnLeft,
    GoStraight,
    TurnRight,
};

global_variable v2i Normals[Path_Count];

inline void
InitializeNormals()
{
    Normals[Path_CornerTopLeft    ] = { 1,  1};
    Normals[Path_CornerTopRight   ] = {-1,  1};
    Normals[Path_CornerBottomLeft ] = { 1, -1};
    Normals[Path_CornerBottomRight] = {-1, -1};
}

internal void
SortCarts(state *State)
{
    for(u32 OuterIndex = 0;
        OuterIndex < State->CartCount;
        ++OuterIndex)
    {
        b32 Sorted = true;
        for(u32 InnerIndex = 0;
            (InnerIndex + 1) < State->CartCount;
            ++InnerIndex)
        {
            cart *A = State->Carts + InnerIndex;
            cart *B = State->Carts + InnerIndex + 1;
            if((A->P.y > B->P.y) ||
               ((A->P.y == B->P.y) && (A->P.x > B->P.x)))
            {
                cart Swap = *A;
                *A = *B;
                *B = Swap;
                Sorted = false;
            }
        }
        if(Sorted)
        {
            break;
        }
    }
}

internal check_collision_result
CheckCollision(state *State, u32 MovedCartIndex)
{
    check_collision_result Result = {};
    cart MovedCart = State->Carts[MovedCartIndex];
    for(u32 CartIndex = 0;
        CartIndex < State->CartCount;
        ++CartIndex)
    {
        if(CartIndex != MovedCartIndex)
        {
            cart Cart = State->Carts[CartIndex];
            if(!Cart.Removed &&
               (Cart.P.x == MovedCart.P.x) &&
               (Cart.P.y == MovedCart.P.y))
            {
                Result.Collided = true;
                Result.OtherCartIndex = CartIndex;
                break;
            }
        }
    }
    return(Result);
}

internal void
Tick(state *State)
{
    for(u32 CartIndex = 0;
        CartIndex < State->CartCount;
        ++CartIndex)
    {
        cart *Cart = State->Carts + CartIndex;

        if(!Cart->Removed)
        {
            Cart->P.x += Cart->V.x;
            Cart->P.y += Cart->V.y;

            check_collision_result CheckResult = CheckCollision(State, CartIndex);
            if(CheckResult.Collided)
            {
                if(State->FirstCollisionP.x == INVALID_COORD)
                {
                    State->FirstCollisionP = Cart->P;
                }
                Cart->Removed = true;
                Assert(!State->Carts[CheckResult.OtherCartIndex].Removed);
                State->Carts[CheckResult.OtherCartIndex].Removed = true;
            }

            if(!Cart->Removed)
            {
                path Path = (path)State->Map[Cart->P.y*State->MapWidth + Cart->P.x];
                switch(Path)
                {
                    case Path_Horizontal:
                    case Path_Vertical:
                    {
                        // NOTE(slava): Nothing to do
                    } break;

                    case Path_Intersection:
                    {
                        Cart->V = Multiply(TurnMatrices[Cart->TurnMatrixIndex], Cart->V);
                        Cart->TurnMatrixIndex = (Cart->TurnMatrixIndex + 1) % ArrayCount(TurnMatrices);
                    } break;

                    case Path_CornerTopLeft:
                    case Path_CornerTopRight:
                    case Path_CornerBottomLeft:
                    case Path_CornerBottomRight:
                    {
                        // NOTE(slava): Reflect the velocity vector
                        v2i Normal = Normals[Path];
                        Cart->V.x += Normal.x;
                        Cart->V.y += Normal.y;
                    } break;

                    InvalidDefaultCase;
                }
            }
        }
    }

    for(u32 CartIndex = 0;
        CartIndex < State->CartCount;
        )
    {
        cart *Cart = State->Carts + CartIndex;
        if(Cart->Removed)
        {
            *Cart = State->Carts[--State->CartCount];
        }
        else
        {
            ++CartIndex;
        }
    }

    SortCarts(State);
}

inline b32
IsHorizontal(char C)
{
    b32 Result = ((C == '-') ||
                  (C == '+') ||
                  (C == '<') ||
                  (C == '>'));
    return(Result);
}

internal state
ParseInput(char *Input)
{
    state Result = {};
    Result.FirstCollisionP = {INVALID_COORD, INVALID_COORD};
    Result.MapHeight = CountLines(Input);

    char *FirstEndOfLine = Input;
    while(!IsEndOfLine(*FirstEndOfLine))
    {
        ++FirstEndOfLine;
    }
    Result.MapWidth = (u32)(FirstEndOfLine - Input);

    Result.Map = (u8 *)malloc(Result.MapWidth * Result.MapHeight * sizeof(u8));

    for(char *At = Input;
        *At;
        ++At)
    {
        if((*At == '>') ||
           (*At == '^') ||
           (*At == '<') ||
           (*At == 'v'))
        {
            ++Result.CartCount;
        }
    }

    Result.Carts = (cart *)calloc(Result.CartCount, sizeof(cart));

    char *At = Input;
    u8 *MapAt = Result.Map;
    u32 CartIndex = 0;

    for(s32 Y = 0;
        Y < Result.MapHeight;
        ++Y)
    {
        for(s32 X = 0;
            X < Result.MapWidth;
            ++X)
        {
            path Path = Path_None;
            switch(*At)
            {
                case ' ':
                {
                    // NOTE(slava): Nothing to do
                } break;

                case '-':
                {
                    Path = Path_Horizontal;
                } break;

                case '|':
                {
                    Path = Path_Vertical;
                } break;

                case '+':
                {
                    Path = Path_Intersection;
                } break;
                
                case '/':
                {
                    if(X == 0)
                    {
                        Path = Path_CornerTopLeft;
                    }
                    else
                    {
                        if(IsHorizontal(*(At - 1)))
                        {
                            Path = Path_CornerBottomRight;
                        }
                        else
                        {
                            Path = Path_CornerTopLeft;
                        }
                    }
                } break;
                
                case '\\':
                {
                    if(X == 0)
                    {
                        Path = Path_CornerBottomLeft;
                    }
                    else
                    {
                        if(IsHorizontal(*(At - 1)))
                        {
                            Path = Path_CornerTopRight;
                        }
                        else
                        {
                            Path = Path_CornerBottomLeft;
                        }
                    }
                } break;

                case '>':
                {
                    Path = Path_Horizontal;
                    Result.Carts[CartIndex].P = {X, Y};
                    Result.Carts[CartIndex].V = {1, 0};
                    ++CartIndex;
                } break;

                case '<':
                {
                    Path = Path_Horizontal;
                    Result.Carts[CartIndex].P = {X, Y};
                    Result.Carts[CartIndex].V = {-1, 0};
                    ++CartIndex;
                } break;

                case '^':
                {
                    Path = Path_Vertical;
                    Result.Carts[CartIndex].P = {X, Y};
                    Result.Carts[CartIndex].V = {0, -1};
                    ++CartIndex;
                } break;

                case 'v':
                {
                    Path = Path_Vertical;
                    Result.Carts[CartIndex].P = {X, Y};
                    Result.Carts[CartIndex].V = {0, 1};
                    ++CartIndex;
                } break;

                InvalidDefaultCase;
            }
            *MapAt++ = (u8)Path;
            ++At;
        }

        while(IsEndOfLine(*At))
        {
            ++At;
        }
    }

    Assert(CartIndex == Result.CartCount);

    return(Result);
}

#if DEBUG_OUTPUT
internal void
PrintState(state *State)
{
    char *PrintedMap = (char *)malloc(State->MapWidth * State->MapHeight * sizeof(char));
    u8 *MapAt = State->Map;
    char *PrintedMapAt = PrintedMap;
    for(s32 Y = 0;
        Y < State->MapHeight;
        ++Y)
    {
        for(s32 X = 0;
            X < State->MapWidth;
            ++X)
        {
            switch(*MapAt)
            {
                case Path_None:
                {
                    *PrintedMapAt = ' ';
                } break;
                
                case Path_Horizontal:
                {
                    *PrintedMapAt = '-';
                } break;
                
                case Path_Vertical:
                {
                    *PrintedMapAt = '|';
                } break;
                
                case Path_Intersection:
                {
                    *PrintedMapAt = '+';
                } break;
                
                case Path_CornerTopLeft:
                {
                    *PrintedMapAt = '/';
                } break;
                
                case Path_CornerTopRight:
                {
                    *PrintedMapAt = '\\';
                } break;
                
                case Path_CornerBottomLeft:
                {
                    *PrintedMapAt = '\\';
                } break;
                
                case Path_CornerBottomRight:
                {
                    *PrintedMapAt = '/';
                } break;

                InvalidDefaultCase;
            }
            ++MapAt;
            ++PrintedMapAt;
        }
    }

    for(u32 CartIndex = 0;
        CartIndex < State->CartCount;
        ++CartIndex)
    {
        cart Cart = State->Carts[CartIndex];
        char Char;
        if(Cart.V.y == 0)
        {
            if(Cart.V.x > 0)
            {
                Char = '>';
            }
            else
            {
                Char = '<';
            }
        }
        else
        {
            if(Cart.V.y > 0)
            {
                Char = 'v';
            }
            else
            {
                Char = '^';
            }
        }
        PrintedMap[Cart.P.y*State->MapWidth + Cart.P.x] = Char;
    }

    PrintedMapAt = PrintedMap;
    for(s32 Y = 0;
        Y < State->MapHeight;
        ++Y)
    {
        for(s32 X = 0;
            X < State->MapWidth;
            ++X)
        {
            printf("%c", *PrintedMapAt++);
        }
        printf("\n");
    }
    printf("\n");

    free(PrintedMap);
}
#else
#define PrintState(...)
#endif

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        InitializeNormals();
        state State = ParseInput(Input);
        PrintState(&State);
        while(State.CartCount > 1)
        {
            Tick(&State);
            PrintState(&State);
        }
        printf("%d,%d\n", State.FirstCollisionP.x, State.FirstCollisionP.y);

        Assert(State.CartCount == 1);
        cart LastCart = State.Carts[0];
        printf("%d,%d\n", LastCart.P.x, LastCart.P.y);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
