#if !defined(MAIN_H)
#define MAIN_H

#define ELF_COUNT 2

struct state
{
    u32 MaxScoreCount;
    u32 ScoreCount;
    u8 *Scores;

    u32 ScoreAt[ELF_COUNT];
};

#endif
