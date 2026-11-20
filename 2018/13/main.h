#if !defined(MAIN_H)
#define MAIN_H

enum path
{
    Path_None,
    Path_Horizontal,
    Path_Vertical,
    Path_Intersection,
    Path_CornerTopLeft,
    Path_CornerTopRight,
    Path_CornerBottomLeft,
    Path_CornerBottomRight,
    Path_Count,
};

union v2i
{
    struct
    {
        s32 x, y;
    };
    s32 E[2];
};

struct mat2i
{
    s32 E[2][2];
};

inline v2i
Multiply(mat2i M, v2i V)
{
    v2i Result;
    Result.E[0] = M.E[0][0]*V.E[0] + M.E[0][1]*V.E[1];
    Result.E[1] = M.E[1][0]*V.E[0] + M.E[1][1]*V.E[1];
    return(Result);
}

struct cart
{
    v2i P;
    v2i V;
    u8 TurnMatrixIndex;
    b32 Removed;
};

struct state
{
    s32 MapWidth;
    s32 MapHeight;
    u8 *Map;

    u32 CartCount;
    cart *Carts;

#define INVALID_COORD -1
    v2i FirstCollisionP;
};

struct check_collision_result
{
    b32 Collided;
    u32 OtherCartIndex;
};

#endif
