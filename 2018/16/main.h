#if !defined(MAIN_H)
#define MAIN_H

struct tuple
{
    u32 E[4];
};

struct sample
{
    tuple Registers[2];
    tuple Instruction;
};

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

struct parsed_input
{
    u32 SampleCount;
    sample *Samples;

    u32 InstructionCount;
    tuple *Instructions;
};

#endif
