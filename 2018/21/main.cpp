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

inline void
PrintRegisters(u32 RegisterCount, u32 *Registers)
{
    printf("[");
    for(u32 RegisterIndex = 0;
        RegisterIndex < RegisterCount;
        ++RegisterIndex)
    {
        if(RegisterIndex)
        {
            printf(", ");
        }
        printf("%u", Registers[RegisterIndex]);
    }
    printf("]");
}

internal void
ConvertToC(parsed_input Parsed)
{
    for(u32 InstructionIndex = 0;
        InstructionIndex < Parsed.InstructionCount;
        ++InstructionIndex)
    {
        instruction Inst = Parsed.Instructions[InstructionIndex];

        printf("// %u: %s %u %u %u\n", InstructionIndex, InstructionTypeStrings[Inst.Type], Inst.InputA, Inst.InputB, Inst.OutputRegisterIndex);
        printf("r%u = ", Inst.OutputRegisterIndex);

        switch(Inst.Type)
        {
            case Instruction_addr:
            {
                printf("r%u", Inst.InputA);
                printf(" + ");
                printf("r%u", Inst.InputB);
            } break;

            case Instruction_addi:
            {
                printf("r%u", Inst.InputA);
                printf(" + ");
                printf("%u", Inst.InputB);
            } break;

            case Instruction_mulr:
            {
                printf("r%u", Inst.InputA);
                printf(" * ");
                printf("r%u", Inst.InputB);
            } break;

            case Instruction_muli:
            {
                printf("r%u", Inst.InputA);
                printf(" * ");
                printf("%u", Inst.InputB);
            } break;

            case Instruction_banr:
            {
                printf("r%u", Inst.InputA);
                printf(" & ");
                printf("r%u", Inst.InputB);
            } break;

            case Instruction_bani:
            {
                printf("r%u", Inst.InputA);
                printf(" & ");
                printf("%u", Inst.InputB);
            } break;

            case Instruction_borr:
            {
                printf("r%u", Inst.InputA);
                printf(" | ");
                printf("r%u", Inst.InputB);
            } break;

            case Instruction_bori:
            {
                printf("r%u", Inst.InputA);
                printf(" | ");
                printf("%u", Inst.InputB);
            } break;

            case Instruction_setr:
            {
                printf("r%u", Inst.InputA);
            } break;

            case Instruction_seti:
            {
                printf("%u", Inst.InputA);
            } break;

            case Instruction_gtir:
            {
                printf("(%u > r%u)", Inst.InputA, Inst.InputB);
            } break;

            case Instruction_gtri:
            {
                printf("(r%u > %u)", Inst.InputA, Inst.InputB);
            } break;

            case Instruction_gtrr:
            {
                printf("(r%u > r%u)", Inst.InputA, Inst.InputB);
            } break;

            case Instruction_eqir:
            {
                printf("(%u == r%u)", Inst.InputA, Inst.InputB);
            } break;

            case Instruction_eqri:
            {
                printf("(r%u == %u)", Inst.InputA, Inst.InputB);
            } break;

            case Instruction_eqrr:
            {
                printf("(r%u == r%u)", Inst.InputA, Inst.InputB);
            } break;

            InvalidDefaultCase;
        }

        printf(";\n");
    }
}

internal void
Solve(parsed_input Parsed)
{
    u8 *SeenValues = (u8 *)calloc(0xFFFFFF, sizeof(u8));
    u32 ShiftedReg = 0;

    for(u32 InstructionIndex = 0;
        InstructionIndex < Parsed.InstructionCount;
        ++InstructionIndex)
    {
        instruction Inst = Parsed.Instructions[InstructionIndex];

        if(Inst.Type == Instruction_gtrr)
        {
            ShiftedReg = ((Inst.InputA == Inst.OutputRegisterIndex) ? Inst.InputB : Inst.InputA);
        }
    }

    u32 IP = 0;
    u32 Registers[6] = {};
    u32 PrevValue = 0;
    b32 IsFirstValue = true;

    while(IP < Parsed.InstructionCount)
    {
        Registers[Parsed.IPRegisterIndex] = IP;
        instruction Inst = Parsed.Instructions[IP];

#if DEBUG_OUTPUT
        printf("ip=%u ", IP);
        PrintRegisters(ArrayCount(Registers), Registers);
        printf(" ");
        printf("%s %u %u %u", InstructionTypeStrings[Inst.Type], Inst.InputA, Inst.InputB, Inst.OutputRegisterIndex);
        printf(" ");
#endif

        if(Inst.Type == Instruction_gtrr)
        {
            Registers[Inst.OutputRegisterIndex] = 1;
        }
        else if((Inst.Type == Instruction_setr) && (Inst.OutputRegisterIndex == ShiftedReg))
        {
            Registers[ShiftedReg] >>= 8;
        }
        else
        {
            if(Inst.Type == Instruction_eqrr)
            {
                u32 CheckedReg = ((Inst.InputA != 0) ? Inst.InputA : Inst.InputB);
                u32 Value = Registers[CheckedReg];
                if(IsFirstValue)
                {
                    IsFirstValue = false;
                    printf("%u\n", Value);
                }
                if(SeenValues[Value])
                {
                    printf("%u\n", PrevValue);
                    break;
                }
                else
                {
                    SeenValues[Value] = true;
                }
                PrevValue = Value;
            } 
            ExecuteInstruction(Registers, Inst);
        }

#if DEBUG_OUTPUT
        PrintRegisters(ArrayCount(Registers), Registers);
        printf("\n");
#endif

        IP = Registers[Parsed.IPRegisterIndex];
        ++IP;
    }

    free(SeenValues);
}

int
main(int ArgCount, char **Args)
{
    char *InputFileName = ((ArgCount > 1) ? Args[1] : "input.txt");
    char *Input = ReadEntireFileAndNullTerminate(InputFileName);
    if(Input)
    {
        parsed_input Parsed = ParseInput(Input);
        //ConvertToC(Parsed);
        Solve(Parsed);
    }
    else
    {
        fprintf(stderr, "Failed to read %s\n", InputFileName);
    }
    return(0);
}
