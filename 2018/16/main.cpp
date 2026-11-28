#include "lib.h"
#include "main.h"

inline b32
TupleEquals(tuple A, tuple B)
{
    b32 Result = true;
    for(u32 Index = 0;
        Index < ArrayCount(A.E);
        ++Index)
    {
        if(A.E[Index] != B.E[Index])
        {
            Result = false;
            break;
        }
    }
    return(Result);
}

inline u32
GetRegister(tuple *Registers, u32 RegisterIndex)
{
    Assert(RegisterIndex < ArrayCount(Registers->E));
    u32 Result = Registers->E[RegisterIndex];
    return(Result);
}

inline void
SetRegister(tuple *Registers, u32 RegisterIndex, u32 Value)
{
    Assert(RegisterIndex < ArrayCount(Registers->E));
    Registers->E[RegisterIndex] = Value;
}

internal tuple
ExecuteInstruction(tuple Registers, instruction_type Type, u32 InputA, u32 InputB,
                   u32 OutputRegisterIndex)
{
    tuple Result = Registers;
    switch(Type)
    {
        case Instruction_addr:
        {
            u32 Value = GetRegister(&Registers, InputA) + GetRegister(&Registers, InputB);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_addi:
        {
            u32 Value = GetRegister(&Registers, InputA) + InputB;
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_mulr:
        {
            u32 Value = GetRegister(&Registers, InputA) * GetRegister(&Registers, InputB);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_muli:
        {
            u32 Value = GetRegister(&Registers, InputA) * InputB;
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_banr:
        {
            u32 Value = GetRegister(&Registers, InputA) & GetRegister(&Registers, InputB);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_bani:
        {
            u32 Value = GetRegister(&Registers, InputA) & InputB;
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_borr:
        {
            u32 Value = GetRegister(&Registers, InputA) | GetRegister(&Registers, InputB);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_bori:
        {
            u32 Value = GetRegister(&Registers, InputA) | InputB;
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_setr:
        {
            u32 Value = GetRegister(&Registers, InputA);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_seti:
        {
            u32 Value = InputA;
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_gtir:
        {
            u32 Value = ((InputA > GetRegister(&Registers, InputB)) ? 1 : 0);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_gtri:
        {
            u32 Value = ((GetRegister(&Registers, InputA) > InputB) ? 1 : 0);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_gtrr:
        {
            u32 Value = ((GetRegister(&Registers, InputA) > GetRegister(&Registers, InputB)) ? 1 : 0);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_eqir:
        {
            u32 Value = ((InputA == GetRegister(&Registers, InputB)) ? 1 : 0);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_eqri:
        {
            u32 Value = ((GetRegister(&Registers, InputA) == InputB) ? 1 : 0);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        case Instruction_eqrr:
        {
            u32 Value = ((GetRegister(&Registers, InputA) == GetRegister(&Registers, InputB)) ? 1 : 0);
            SetRegister(&Result, OutputRegisterIndex, Value);
        } break;

        InvalidDefaultCase;
    }
    return(Result);
}

internal tuple
ParseRegisters(parser *Parser)
{
    tuple Result = {};
    SkipChar(Parser, '[');
    for(u32 Index = 0;
        Index < ArrayCount(Result.E);
        ++Index)
    {
        if(Index > 0)
        {
            SkipString(Parser, ", ");
        }
        Result.E[Index] = ParseU32(Parser);
    }
    SkipChar(Parser, ']');
    return(Result);
}

internal tuple
ParseInstruction(parser *Parser)
{
    tuple Result = {};
    for(u32 Index = 0;
        Index < ArrayCount(Result.E);
        ++Index)
    {
        if(Index > 0)
        {
            SkipChar(Parser, ' ');
        }
        Result.E[Index] = ParseU32(Parser);
    }
    return(Result);
}

internal sample
ParseSample(parser *Parser)
{
    sample Result;
    SkipString(Parser, "Before:");
    SkipWhitespace(Parser);
    Result.Registers[0] = ParseRegisters(Parser);
    SkipWhitespace(Parser);
    Result.Instruction = ParseInstruction(Parser);
    SkipWhitespace(Parser);
    SkipString(Parser, "After:");
    SkipWhitespace(Parser);
    Result.Registers[1] = ParseRegisters(Parser);
    return(Result);
}

internal parsed_input
ParseInput(char *Input)
{
    parsed_input Result = {};
    for(char *At = Input;
        *At;
        ++At)
    {
        if(*At == 'B')
        {
            ++Result.SampleCount;
        }
    }
    Result.Samples = (sample *)malloc(Result.SampleCount * sizeof(sample));

    parser Parser = {Input};

    for(u32 SampleIndex = 0;
        SampleIndex < Result.SampleCount;
        ++SampleIndex)
    {
        Result.Samples[SampleIndex] = ParseSample(&Parser);
        SkipWhitespace(&Parser);
    }

    Result.InstructionCount = CountLines(Parser.At);
    Result.Instructions = (tuple *)malloc(Result.InstructionCount * sizeof(tuple));

    for(u32 InstructionIndex = 0;
        InstructionIndex < Result.InstructionCount;
        ++InstructionIndex)
    {
        Result.Instructions[InstructionIndex] = ParseInstruction(&Parser);
        SkipWhitespace(&Parser);
    }

    return(Result);
}

internal void
SolvePart1(parsed_input Parsed)
{
    u32 MatchedSampleCount = 0;

    for(u32 SampleIndex = 0;
        SampleIndex < Parsed.SampleCount;
        ++SampleIndex)
    {
        sample *Sample = Parsed.Samples + SampleIndex;
        u32 MatchedInstructionCount = 0;

        for(u32 Type = Instruction_None + 1;
            Type < Instruction_Count;
            ++Type)
        {
            tuple NewRegisters = ExecuteInstruction(Sample->Registers[0],
                                                    (instruction_type)Type,
                                                    Sample->Instruction.E[1],
                                                    Sample->Instruction.E[2],
                                                    Sample->Instruction.E[3]);
            if(TupleEquals(NewRegisters, Sample->Registers[1]))
            {
                ++MatchedInstructionCount;
            }
        }

        if(MatchedInstructionCount >= 3)
        {
            ++MatchedSampleCount;
        }
    }

    printf("%u\n", MatchedSampleCount);
}

internal void
SolvePart2(parsed_input Parsed)
{
    u32 SampleCount = Parsed.SampleCount;
    sample *Samples = (sample *)malloc(SampleCount * sizeof(sample));
    for(u32 SampleIndex = 0;
        SampleIndex < SampleCount;
        ++SampleIndex)
    {
        Samples[SampleIndex] = Parsed.Samples[SampleIndex];
    }

    instruction_type OpcodeToInstruction[Instruction_Count - 1] = {};

    u32 UnmatchedInstructionCount = Instruction_Count - 1;
    instruction_type UnmatchedInstructions[Instruction_Count - 1];
    for(u32 Type = Instruction_None + 1;
        Type < Instruction_Count;
        ++Type)
    {
        UnmatchedInstructions[Type - 1] = (instruction_type)Type;
    }

    while(UnmatchedInstructionCount != 0)
    {
        u32 MatchedInstructionIndex = 0;
        u32 MatchedOpcode = 0;

        for(u32 SampleIndex = 0;
            SampleIndex < SampleCount;
            ++SampleIndex)
        {
            sample *Sample = Samples + SampleIndex;
            u32 MatchedInstructionCount = 0;

            for(u32 UnmatchedIndex = 0;
                UnmatchedIndex < UnmatchedInstructionCount;
                ++UnmatchedIndex)
            {
                instruction_type Type = (instruction_type)UnmatchedInstructions[UnmatchedIndex];
                tuple NewRegisters = ExecuteInstruction(Sample->Registers[0],
                                                        (instruction_type)Type,
                                                        Sample->Instruction.E[1],
                                                        Sample->Instruction.E[2],
                                                        Sample->Instruction.E[3]);
                if(TupleEquals(NewRegisters, Sample->Registers[1]))
                {
                    ++MatchedInstructionCount;
                    MatchedInstructionIndex = UnmatchedIndex;
                }
            }

            Assert(MatchedInstructionCount >= 1);
            if(MatchedInstructionCount == 1)
            {
                MatchedOpcode = Sample->Instruction.E[0];
                break;
            }
        }

        Assert(OpcodeToInstruction[MatchedOpcode] == Instruction_None);
        OpcodeToInstruction[MatchedOpcode] = UnmatchedInstructions[MatchedInstructionIndex];

        // NOTE(slava): Remove matched instruction
        UnmatchedInstructions[MatchedInstructionIndex] = UnmatchedInstructions[--UnmatchedInstructionCount];

        // NOTE(slava): Remove matched samples
        for(u32 SampleIndex = 0;
            SampleIndex < SampleCount;
            )
        {
            sample *Sample = Samples + SampleIndex;
            if(Sample->Instruction.E[0] == MatchedOpcode)
            {
                Samples[SampleIndex] = Samples[--SampleCount];
            }
            else
            {
                ++SampleIndex;
            }
        }
    }

    tuple Registers = {};
    for(u32 InstructionIndex = 0;
        InstructionIndex < Parsed.InstructionCount;
        ++InstructionIndex)
    {
        tuple Instruction = Parsed.Instructions[InstructionIndex];
        instruction_type Type = OpcodeToInstruction[Instruction.E[0]];
        Registers = ExecuteInstruction(Registers,
                                       Type,
                                       Instruction.E[1],
                                       Instruction.E[2],
                                       Instruction.E[3]);
    }

    printf("%u\n", Registers.E[0]);

    free(Samples);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        parsed_input Parsed = ParseInput(Input);
        SolvePart1(Parsed);
        SolvePart2(Parsed);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
