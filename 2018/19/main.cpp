#include "lib.h"
#include "main.h"

internal void
ExecuteInstruction(u32 *Registers, instruction Inst)
{
    switch(Inst.Type)
    {
        case Instruction_addr:
        {
            u32 Value = Registers[Inst.InputA] + Registers[Inst.InputB];
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_addi:
        {
            u32 Value = Registers[Inst.InputA] + Inst.InputB;
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_mulr:
        {
            u32 Value = Registers[Inst.InputA] * Registers[Inst.InputB];
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_muli:
        {
            u32 Value = Registers[Inst.InputA] * Inst.InputB;
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_banr:
        {
            u32 Value = Registers[Inst.InputA] & Registers[Inst.InputB];
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_bani:
        {
            u32 Value = Registers[Inst.InputA] & Inst.InputB;
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_borr:
        {
            u32 Value = Registers[Inst.InputA] | Registers[Inst.InputB];
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_bori:
        {
            u32 Value = Registers[Inst.InputA] | Inst.InputB;
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_setr:
        {
            u32 Value = Registers[Inst.InputA];
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_seti:
        {
            u32 Value = Inst.InputA;
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_gtir:
        {
            u32 Value = ((Inst.InputA > Registers[Inst.InputB]) ? 1 : 0);
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_gtri:
        {
            u32 Value = ((Registers[Inst.InputA] > Inst.InputB) ? 1 : 0);
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_gtrr:
        {
            u32 Value = ((Registers[Inst.InputA] > Registers[Inst.InputB]) ? 1 : 0);
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_eqir:
        {
            u32 Value = ((Inst.InputA == Registers[Inst.InputB]) ? 1 : 0);
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_eqri:
        {
            u32 Value = ((Registers[Inst.InputA] == Inst.InputB) ? 1 : 0);
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        case Instruction_eqrr:
        {
            u32 Value = ((Registers[Inst.InputA] == Registers[Inst.InputB]) ? 1 : 0);
            Registers[Inst.OutputRegisterIndex] = Value;
        } break;

        InvalidDefaultCase;
    }
}

inline instruction_type
ParseInstructionType(parser *Parser)
{
    instruction_type Result = Instruction_None;
    str Word = ParseWord(Parser);
    if(StringsAreEqual(Word, "addr"))
    {
        Result = Instruction_addr;
    }
    else if(StringsAreEqual(Word, "addi"))
    {
        Result = Instruction_addi;
    }
    else if(StringsAreEqual(Word, "mulr"))
    {
        Result = Instruction_mulr;
    }
    else if(StringsAreEqual(Word, "muli"))
    {
        Result = Instruction_muli;
    }
    else if(StringsAreEqual(Word, "banr"))
    {
        Result = Instruction_banr;
    }
    else if(StringsAreEqual(Word, "bani"))
    {
        Result = Instruction_bani;
    }
    else if(StringsAreEqual(Word, "borr"))
    {
        Result = Instruction_borr;
    }
    else if(StringsAreEqual(Word, "bori"))
    {
        Result = Instruction_bori;
    }
    else if(StringsAreEqual(Word, "setr"))
    {
        Result = Instruction_setr;
    }
    else if(StringsAreEqual(Word, "seti"))
    {
        Result = Instruction_seti;
    }
    else if(StringsAreEqual(Word, "gtir"))
    {
        Result = Instruction_gtir;
    }
    else if(StringsAreEqual(Word, "gtri"))
    {
        Result = Instruction_gtri;
    }
    else if(StringsAreEqual(Word, "gtrr"))
    {
        Result = Instruction_gtrr;
    }
    else if(StringsAreEqual(Word, "eqir"))
    {
        Result = Instruction_eqir;
    }
    else if(StringsAreEqual(Word, "eqri"))
    {
        Result = Instruction_eqri;
    }
    else if(StringsAreEqual(Word, "eqrr"))
    {
        Result = Instruction_eqrr;
    }
    else
    {
        InvalidCodePath;
    }
    return(Result);
}

inline instruction
ParseInstruction(parser *Parser)
{
    instruction Result;
    Result.Type = ParseInstructionType(Parser);
    SkipWhitespace(Parser);
    Result.InputA = ParseU32(Parser);
    SkipWhitespace(Parser);
    Result.InputB = ParseU32(Parser);
    SkipWhitespace(Parser);
    Result.OutputRegisterIndex = ParseU32(Parser);
    return(Result);
}

internal parsed_input
ParseInput(char *Input)
{
    parsed_input Result = {};

    parser Parser = {Input};
    SkipString(&Parser, "#ip ");
    Result.IPRegisterIndex = ParseU32(&Parser);
    SkipWhitespace(&Parser);

    Result.InstructionCount = CountLines(Parser.At);
    Result.Instructions = (instruction *)malloc(Result.InstructionCount * sizeof(instruction));

    for(u32 InstructionIndex = 0;
        InstructionIndex < Result.InstructionCount;
        ++InstructionIndex)
    {
        Result.Instructions[InstructionIndex] = ParseInstruction(&Parser);
        SkipWhitespace(&Parser);
    }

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
        u32 IP = 0;
        u32 Registers[6] = {};
        while(IP < Parsed.InstructionCount)
        {
            Registers[Parsed.IPRegisterIndex] = IP;
            ExecuteInstruction(Registers, Parsed.Instructions[IP]);
            IP = Registers[Parsed.IPRegisterIndex];
            ++IP;
        }
        printf("%u\n", Registers[0]);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
