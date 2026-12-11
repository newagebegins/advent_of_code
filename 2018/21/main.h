#if !defined(MAIN_H)
#define MAIN_H

#define DEBUG_OUTPUT 0

enum instruction_type
{
    Instruction_None,
    Instruction_addr,
    Instruction_addi,
    Instruction_mulr,
    Instruction_muli,
    Instruction_banr,
    Instruction_bani,
    Instruction_borr,
    Instruction_bori,
    Instruction_setr,
    Instruction_seti,
    Instruction_gtir,
    Instruction_gtri,
    Instruction_gtrr,
    Instruction_eqir,
    Instruction_eqri,
    Instruction_eqrr,
    Instruction_Count,
};

global_variable char *InstructionTypeStrings[Instruction_Count] =
{
    "(none)",
    "addr",
    "addi",
    "mulr",
    "muli",
    "banr",
    "bani",
    "borr",
    "bori",
    "setr",
    "seti",
    "gtir",
    "gtri",
    "gtrr",
    "eqir",
    "eqri",
    "eqrr",
};

struct instruction
{
    instruction_type Type;
    u32 InputA;
    u32 InputB;
    u32 OutputRegisterIndex;
};

struct parsed_input
{
    u32 IPRegisterIndex;

    u32 InstructionCount;
    instruction *Instructions;
};

#endif
