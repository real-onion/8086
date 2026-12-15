#include <stdio.h>
// #include <assert.h>

// #define ASSERT(e) assert(e)

#include "base/base.h"
#include "8086_main.h"

#include <windows.h>


int line_counter = 1;
int label_counter = 1;
int bytes;
int global_address;
char segment_override[256];

static void PrintStateDiff(registers OldReg, flags OldFlags, registers NewReg, flags NewFlags)
{
	const char *reg_names[] = {"ax", "bx", "cx", "dx", "sp", "bp", "si", "di", "cs", "ds", "ss", "es", "ip"};
	// char **reg_names_ = (char**)reg_names;
	char flag_names[] = "TDIOSZAPC";
	for (int i = 0; i < ARRAY_LENGTH(reg_names); i++)
	{
		u16 old_value = *(u16*)&OldReg.memory[i*2];
		u16 new_value = *(u16*)&NewReg.memory[i*2];
		if (old_value != new_value)
		{
			printf("%s:0x%x->0x%x ", reg_names[i], old_value, new_value);
		}
	}
	b32 is_different = false;
	for (int i = 0; i < ARRAY_LENGTH(flag_names)-1; i++)
	{
		u8 old_value = OldFlags.memory[i];
		u8 new_value = NewFlags.memory[i];
		if (old_value != new_value)
		{
			is_different = true;
			break;
		}
	}
	if (is_different)
	{
		printf("flags:");
		for (int i = 0; i < ARRAY_LENGTH(flag_names)-1; i++)
		{
			if (OldFlags.memory[i])
			{
				printf("%c", flag_names[i]);
			}
		}
		printf("->");
		for (int i = 0; i < ARRAY_LENGTH(flag_names)-1; i++)
		{
			if (NewFlags.memory[i])
			{
				printf("%c", flag_names[i]);
			}
		}
	}
	printf("\n");
}
static void PrintNonZero(registers Reg, flags Flags)
{
	const char *reg_names[] = {"ax", "bx", "cx", "dx", "sp", "bp", "si", "di", "cs", "ds", "ss", "es", "ip"};
	char flag_names[] = "TDIOSZAPC";
	printf("\nFinal registers:\n");
	for (int i = 0; i < ARRAY_LENGTH(reg_names); i++)
	{
		u16 value = *(u16*)&Reg.memory[i*2];
		if (value != 0)
		{
			printf("      %s: 0x%04x (%d)\n", reg_names[i], value, value);
		}
	}

	printf("   flags: ");
	for (int i = 0; i < ARRAY_LENGTH(flag_names)-1; i++)
	{
		u8 value = Flags.memory[i];
		if (Flags.memory[i])
		{
			printf("%c", flag_names[i]);
		}
	}
	
	printf("\n");
}

u8 GetBit(u8 *num, int bit_index)
{
	u8 result = (*num & (1 << bit_index)) >> bit_index;
	return result;
}
void SetBit(u8 *num, int bit_index, u8 bit)
{
	*num = *num | (bit << bit_index);
}
u16 NegToPos(u16 num)
{
	u16 result;
	result = ~num + 1;
	return result;
}
void AddBitByBit(int Wide, u8 *first, u8 *second, u8 *final_result, flags *Flags, b32 Sign)
{
	u8 carry = 0;
	u8 auxiliary = 0;
	u8 overflow = 0;
	u8 zero = 1;
	u8 parity = 1;
	u8 sign;
	for (int i = 0; i <= Wide; i++)
	{
		*final_result = 0;
		u8 old_sign = *first >> 7;
		u8 second_sign = *second >> 7;
		for (int bit_index = 0; bit_index < 8; bit_index++)
		{
			u8 bit1 = GetBit(first, bit_index);
			u8 bit2 = GetBit(second, bit_index);
			u8 result = bit1 + bit2 + carry;
			u8 result_bit = result & 1;
			
			SetBit(final_result, bit_index, result_bit);
			carry = (result & 0b10) >> 1;
			if (carry && i==0 && bit_index == 3)
			{
				auxiliary = 1;
			}
			if (result_bit)
			{
				zero = 0;
				if (i==0)
				{
					parity = 1-parity;
				}
			}
		}
		sign = *final_result >> 7;
		overflow = ((old_sign == second_sign) && (sign != old_sign)) ? 1 : 0;
		
		first++;
		second++;
		final_result++;
	}
	
	Flags->AF = auxiliary;
	Flags->OF = overflow;
	Flags->ZF = zero;
	Flags->PF = parity;
	Flags->CF = carry;
	Flags->SF = sign;
}
void SubBitByBit(int Wide, u8 *first, u8 *second, u8 *final_result, flags *Flags, b32 Sign)
{
	u8 carry = 0; // borrow
	u8 auxiliary = 0;
	u8 overflow = 0;
	u8 zero = 1;
	u8 parity = 1;
	u8 sign;
	for (int i = 0; i <= Wide; i++)
	{
		*final_result = 0;
		u8 old_sign = *first >> 7;
		u8 second_sign = *second >> 7;
		for (int bit_index = 0; bit_index < 8; bit_index++)
		{
			u8 bit1 = GetBit(first, bit_index);
			u8 bit2 = GetBit(second, bit_index);
			u8 result = bit1 - bit2 - carry;
			u8 result_bit = result & 1;
			
			SetBit(final_result, bit_index, result_bit);
			// carry = (result & 0b10) >> 1;
			carry = (bit2 + carry) > bit1;
			if (carry && i==0 && bit_index == 4)
			{
				auxiliary = 1;
			}
			if (result_bit)
			{
				zero = 0;
				if (i==0)
				{
					parity = 1-parity;
				}
			}
		}
		sign = *final_result >> 7;
		overflow = ((old_sign != second_sign) && (sign != old_sign)) ? 1 : 0;
		
		first++;
		second++;
		final_result++;
	}
	
	Flags->AF = auxiliary;
	Flags->OF = overflow;
	Flags->ZF = zero;
	Flags->PF = parity;
	Flags->CF = carry;
	Flags->SF = sign;
}

static void PerformOperation(int type, i8 *first, i8 *second, b32 Wide, b32 Sign, flags *Flags)
{
	switch(type)
	{
		case Command_Mov:
		{
			for (i8 i = 0; i <= Wide; i++)
			{
				*first++ = *second++;
			}
		} break;
		case Command_Cmp:
		case Command_Sub:
		case Command_Add:
		{
			i16 result;
			if (Wide)
			{
				i16 first_ext  = *(i16*)first;
				i16 second_ext = *(i16*)second;

				if (type == Command_Add)
				{
					AddBitByBit(Wide, (u8*)&first_ext, (u8*)&second_ext, (u8*)&result, Flags, Sign);
				}
				else
				{
					SubBitByBit(Wide, (u8*)&first_ext,  (u8*)&second_ext, (u8*)&result, Flags, Sign);
				}
				if (type != Command_Cmp)
				{
					*(u16*)first = (result);
				}
			}
			else
			{
				ASSERT(0);
			}
			
			
		} break;
	}
}



register_info RegToRegInfo(int reg, bool wide)
{
	register_info result = {};
	if (wide)
	{
		switch (reg)
		{
			case 0b000: { result.offset = 0;  result.whole_name = result.name = (char*)"ax"; } break;
			case 0b001: { result.offset = 4;  result.whole_name = result.name = (char*)"cx"; } break;
			case 0b010: { result.offset = 6;  result.whole_name = result.name = (char*)"dx"; } break;
			case 0b011: { result.offset = 2;  result.whole_name = result.name = (char*)"bx"; } break;
			case 0b100: { result.offset = 8;  result.whole_name = result.name = (char*)"sp"; } break;
			case 0b101: { result.offset = 10; result.whole_name = result.name = (char*)"bp"; } break;
			case 0b110: { result.offset = 12; result.whole_name = result.name = (char*)"si"; } break;
			case 0b111: { result.offset = 14; result.whole_name = result.name = (char*)"di"; } break;
		}
	}
	else
	{
		switch (reg)
		{
			case 0b000: { result.offset = 0; result.name = (char*)"al"; result.whole_name = (char*)"ax"; } break;
			case 0b001: { result.offset = 4; result.name = (char*)"cl"; result.whole_name = (char*)"cx"; } break;
			case 0b010: { result.offset = 6; result.name = (char*)"dl"; result.whole_name = (char*)"dx"; } break;
			case 0b011: { result.offset = 2; result.name = (char*)"bl"; result.whole_name = (char*)"bx"; } break;
			case 0b100: { result.offset = 1; result.name = (char*)"ah"; result.whole_name = (char*)"ax"; } break;
			case 0b101: { result.offset = 5; result.name = (char*)"ch"; result.whole_name = (char*)"cx"; } break;
			case 0b110: { result.offset = 7; result.name = (char*)"dh"; result.whole_name = (char*)"dx"; } break;
			case 0b111: { result.offset = 3; result.name = (char*)"bh"; result.whole_name = (char*)"bx"; } break;
		}
	}
	
	return result;
}

size_t Read(void *buffer, size_t size, size_t count/**/, FILE *file)
{
	bytes += size;
	size_t result = fread(buffer, size, 1, file);
	return result;
}

enum special_offset
{
	Offset_BxSi = 1000,
	Offset_BxDi,
	Offset_BpSi,
	Offset_BpDi,
};
i32 ReadRegisterOffset(registers reg, u32 offset)
{
	i32 result = 0;
	switch (offset)
	{
		case Offset_BxSi: { result = reg.bx+reg.si;} break;
		case Offset_BxDi: { result = reg.bx+reg.di;} break;
		case Offset_BpSi: { result = reg.bp+reg.si;} break;
		case Offset_BpDi: { result = reg.bp+reg.di;} break;
		default:
		{
			result = *(u16*)(reg.memory + offset);
		} break;
	}
	return result;
}
register_info RMToRegInfo(int mod, int rm, bool wide)
{
	register_info result = {};
	if (mod == 0b11)
	{
		return RegToRegInfo(rm, wide);
	}
	else
	{
		switch (rm)
		{
			case 0b000: { result.offset = Offset_BxSi; result.name = result.whole_name = (char*)"bx+si"; } break;
			case 0b001: { result.offset = Offset_BxDi; result.name = result.whole_name = (char*)"bx+di"; } break;
			case 0b010: { result.offset = Offset_BpSi; result.name = result.whole_name = (char*)"bp+si"; } break;
			case 0b011: { result.offset = Offset_BpDi; result.name = result.whole_name = (char*)"bp+di"; } break;
			case 0b100: { result.offset = 12; result.name = result.whole_name = (char*)"si"; } break;
			case 0b101: { result.offset = 14; result.name = result.whole_name = (char*)"di"; } break;
			case 0b110: { result.offset = 10; result.name = result.whole_name = (char*)"bp"; } break;
			case 0b111: { result.offset = 2; result.name = result.whole_name = (char*)"bx"; } break;
		}
	}
	
	return result;
}


b32 MatchAndRead(instruction *Instruction, i8 *memory, registers *Regs, token_array Array)
{
	b32 did_match = true;
	u32 bit_pos = 0;
	u32 ip = Regs->ip;
	u32 old_ip = Regs->ip;
	b32 reg_present = false;
	
	if (ip == 0xf)
	{
		int breakpoint_Here = 123;
	}
	
	instruction inst = {};
	u32 operand_counter = 0;
	
	for (i32 TokenIndex = 0; TokenIndex < ARRAY_LENGTH(Array.Elem); TokenIndex++)
	{
		ASSERT(operand_counter <= 2);
		u32 BitsToRead = Array.Elem[TokenIndex].BitsToRead;
		b32 try_to_match = false;
		
		if (Array.Elem[TokenIndex].Type == TOKEN_NULL)
		{
			break;
		}
		
		if (Array.Elem[TokenIndex].Type == TOKEN_DISP)
		{
			if (inst.Mod == 0b10 || inst.Mod == 0b01 || (inst.Mod == 0b00 && inst.R_m == 0b110))
			{
				// Read
				i16 read_value = 0;
				if (inst.Mod == 0b01)
				{
					read_value = *(i8*)(memory + ip);
					BitsToRead = 8;
				}
				else
				{
					read_value = *(i16*)(memory + ip);
					BitsToRead = 16;
				}
				Array.Elem[TokenIndex].Value = read_value;
			}
			else
			{
				continue;
			}
		}
		else if (Array.Elem[TokenIndex].Type == TOKEN_DATA)
		{
			u16 read_value = *(u8*)(memory + ip);
			BitsToRead = 8;
			
			if (inst.Wide && !inst.Sign)
			{
				read_value = *(u16*)(memory + ip);
				BitsToRead = 16;
			}
			
			Array.Elem[TokenIndex].Value = read_value;
		}
		else if (BitsToRead == 0)
		{
			// noop
		}
		else
		{
			if (Array.Elem[TokenIndex].Type == TOKEN_BITS)
			{
				try_to_match = true;
			}

			u8 ReadMask = 0b1111'1111 >> (8 - BitsToRead) << (8 - BitsToRead - bit_pos);
			
			u8 memory_byte = memory[ip];
			u8 read_value = (memory_byte & ReadMask) >> (8 - BitsToRead - bit_pos);
			
			if (try_to_match)
			{
				if (read_value != Array.Elem[TokenIndex].Value)
				{
					did_match = false;
					break;
				}
			}
			else
			{
				Array.Elem[TokenIndex].Value = read_value;
			}
		}
		
		switch (Array.Elem[TokenIndex].Type)
		{
			case TOKEN_NULL:
			case TOKEN_BITS:
			{
				
			} break;
			case TOKEN_MOD:
			{
				inst.Mod = Array.Elem[TokenIndex].Value;
			} break;
			case TOKEN_REG:
			{
				reg_present = true;
				inst.Reg = Array.Elem[TokenIndex].Value;
				inst.Operand[operand_counter].Type = Operand_Register;
				inst.Operand[operand_counter++].RegInfo = RegToRegInfo(inst.Reg, inst.Wide);
			} break;
			case TOKEN_R_M:
			{
				inst.R_m = Array.Elem[TokenIndex].Value;
				if (inst.Mod == 0b11)
				{
					inst.Operand[operand_counter].Type = Operand_Register;
					inst.Operand[operand_counter++].RegInfo = RegToRegInfo(inst.R_m, inst.Wide);
				}
				else if (inst.Mod == 0b00)
				{
					if (inst.R_m == 0b110)
					{
						inst.Operand[operand_counter].Type = Operand_EffectiveAddress;
						// inst.Operand[operand_counter].RegInfo.name = (char*)"";
					}
					else
					{
						inst.Operand[operand_counter].Type = Operand_EffectiveAddress;
						inst.Operand[operand_counter++].RegInfo = RMToRegInfo(inst.Mod, inst.R_m, inst.Wide);
					}
				}
				else
				{
					inst.Operand[operand_counter].Type = Operand_EffectiveAddress;
					inst.Operand[operand_counter].RegInfo = RMToRegInfo(inst.Mod, inst.R_m, inst.Wide);
				}
			} break;
			case TOKEN_WIDE_BIT:
			{
				inst.Wide = Array.Elem[TokenIndex].Value;
			} break;
			case TOKEN_SIGN_BIT:
			{
				inst.Sign = Array.Elem[TokenIndex].Value;
			} break;
			case TOKEN_DEST_BIT:
			{
				inst.Dest = Array.Elem[TokenIndex].Value;
			} break;
			case TOKEN_SR:
			case TOKEN_DISP:
			{
				inst.Operand[operand_counter].Type = Operand_EffectiveAddress;
				inst.Operand[operand_counter++].value = Array.Elem[TokenIndex].Value;
			} break;
			case TOKEN_DATA:
			{
				inst.Operand[operand_counter].Type = Operand_Immediate;
				inst.Operand[operand_counter++].value = Array.Elem[TokenIndex].Value;
			} break;
			case TOKEN_IP_INC_8BIT:
			{
				i16 read_value = *(i8*)(memory + ip);
				BitsToRead = 8;
				Array.Elem[TokenIndex].Value = read_value;
				inst.Operand[operand_counter].Type = Operand_RelativeAddress;
				inst.Operand[operand_counter++].value = read_value;
			} break;
		}
		
		bit_pos = bit_pos + BitsToRead;
		while (bit_pos >= 8)
		{
			bit_pos -= 8;
			ip++;
		}
	}
	
	
	if (!inst.Dest && reg_present)
	{
		operand temp = inst.Operand[0];
		inst.Operand[0] = inst.Operand[1];
		inst.Operand[1] = temp;
	}
	if (did_match)
	{
		inst.OperandCount = operand_counter;
		inst.size = ip - old_ip;
		inst.CommandType = Array.Command;
		*Instruction = inst;
	}
	return did_match;
}

char *CommandTypeToName(u32 CommandType)
{
	switch (CommandType)
	{
		case Command_Mov: { return (char*)"mov"; } break;
		case Command_Add: { return (char*)"add"; } break;
		case Command_Sub: { return (char*)"sub"; } break;
		case Command_Cmp: { return (char*)"cmp"; } break;
		
		case Command_Jo    : { return (char*)"jo";     } break;
		case Command_Jno   : { return (char*)"jno";    } break;
		case Command_Jb    : { return (char*)"jb";     } break;
		case Command_Jnb   : { return (char*)"jnb";    } break;
		case Command_Je    : { return (char*)"je";     } break;
		case Command_Jne   : { return (char*)"jne";    } break;
		case Command_Jbe   : { return (char*)"jbe";    } break;
		case Command_Jnbe  : { return (char*)"jnbe";   } break;
		case Command_Js    : { return (char*)"js";     } break;
		case Command_Jns   : { return (char*)"jns";    } break;
		case Command_Jp    : { return (char*)"jp";     } break;
		case Command_Jnp   : { return (char*)"jnp";    } break;
		case Command_Jl    : { return (char*)"jl";     } break;
		case Command_Jnl   : { return (char*)"jnl";    } break;
		case Command_Jle   : { return (char*)"jle";    } break;
		case Command_Jnle  : { return (char*)"jnle";   } break;
		case Command_Loop  : { return (char*)"loop";   } break;
		case Command_Loopz : { return (char*)"loopz";  } break;
		case Command_Loopnz: { return (char*)"loopnz"; } break;
		case Command_Jcxz  : { return (char*)"jcxz";   } break;
		
		default : { return (char*)"(null)"; } break;
	}
}

instruction_clocks EstimateClocks(instruction inst)
{
	instruction_clocks result = {};
	
	u32 EA = 0;
	for (i32 i = 0; i < inst.OperandCount; i++)
	{
		if (inst.Operand[i].Type == Operand_EffectiveAddress)
		{
			if (inst.Mod == 0b00)
			{
				if (inst.R_m <= 0b011)
				{
					// base + index
					if (inst.R_m == 0b011 || inst.R_m == 0b000)
					{
						EA = 7;
					}
					else
					{
						EA = 8;
					}
				}
				else if (inst.R_m == 0b110)
				{
					// displacement only
					EA = 6;
				}
				else
				{
					// base or index only
					EA = 5;
				}
			}
			else
			{
				if (inst.R_m <= 0b011)
				{
					// displacement + base + index
					if (inst.R_m == 0b011 || inst.R_m == 0b000)
					{
						EA = 11;
					}
					else
					{
						EA = 12;
					}
				}
				else
				{
					// displacement + base or index
					EA = 9;
				}
			}
		}
	}
	
	switch(inst.CommandType)
	{
		default:
		{
			// ASSERT(0);
		} break;
		case Command_Mov:
		{
			if (inst.Operand[0].Type == Operand_Register)
			{
				if (inst.Operand[1].Type == Operand_Immediate)
				{
					result = {4};
				}
				else if (inst.Operand[1].Type == Operand_Register)
				{
					result = {2};
				}
				else if (inst.Operand[1].Type == Operand_EffectiveAddress)
				{
					result = {8, EA, 1};
				}
			}
			else if (inst.Operand[0].Type == Operand_EffectiveAddress)
			{
				if (inst.Operand[1].Type == Operand_Immediate)
				{
					result = {10, EA, 1};
				}
				else if (inst.Operand[1].Type == Operand_Register)
				{
					result = {9, EA, 1};
				}
			}
		} break;
		
		case Command_Add:
		{
			if (inst.Operand[0].Type == Operand_Register)
			{
				if (inst.Operand[1].Type == Operand_Immediate)
				{
					result = {4};
				}
				else if (inst.Operand[1].Type == Operand_Register)
				{
					result = {3};
				}
				else if (inst.Operand[1].Type == Operand_EffectiveAddress)
				{
					result = {9, EA, 1};
				}
			}
			else if (inst.Operand[0].Type == Operand_EffectiveAddress)
			{
				if (inst.Operand[1].Type == Operand_Immediate)
				{
					result = {17, EA, 2};
				}
				else if (inst.Operand[1].Type == Operand_Register)
				{
					result = {16, EA, 2};
				}
			}
		} break;
	}
	
	return result;
}

void PrintCommand(instruction inst, registers OldReg, flags OldFlags, registers *NewReg, flags NewFlags, u32 *total_clocks)
{
	printf("%s ", CommandTypeToName(inst.CommandType));
	for (i32 i = 0; i < inst.OperandCount; i++)
	{
		if (i != 0)
		{
			printf(", ");
		}
		
		if (inst.Operand[i].Type == Operand_Register)
		{
			printf("%s", inst.Operand[i].RegInfo.name);
		}
		else if (inst.Operand[i].Type == Operand_Immediate)
		{
			printf("%d", (u16)inst.Operand[i].value);
		}
		else if (inst.Operand[i].Type == Operand_EffectiveAddress)
		{
			printf("%s [%s%s%d]", (inst.Wide)?"word":"byte", (inst.Operand[i].RegInfo.name)?inst.Operand[i].RegInfo.name:"", ((u16)inst.Operand[i].value>=0)?"+":"", (u16)inst.Operand[i].value);
		}
		else if (inst.Operand[i].Type == Operand_RelativeAddress)
		{
			int offset = inst.Operand[0].value;
			b32 condition = false;
			switch (inst.CommandType)
			{
				// TODO: finish these eventually
				default:{}break;
				case Command_Jo    :{ ASSERT(0); } break;
				case Command_Jno   :{ ASSERT(0); } break;
				case Command_Jb    :{condition = NewFlags.CF;} break;
				case Command_Jnb   :{condition = !NewFlags.CF;} break;
				case Command_Je    :{condition = NewFlags.ZF;} break;
				case Command_Jne   :{condition = !NewFlags.ZF;} break;
				case Command_Jbe   :{ ASSERT(0); } break;
				case Command_Jnbe  :{ ASSERT(0); } break;
				case Command_Js    :{ ASSERT(0); } break;
				case Command_Jns   :{ ASSERT(0); } break;
				case Command_Jp    :{condition = NewFlags.PF;} break;
				case Command_Jnp   :{condition = !NewFlags.PF;} break;
				case Command_Jl    :{ ASSERT(0); } break;
				case Command_Jnl   :{ ASSERT(0); } break;
				case Command_Jle   :{ ASSERT(0); } break;
				case Command_Jnle  :{ ASSERT(0); } break;
				case Command_Loop  :{NewReg->cx--; condition = NewReg->cx != 0;} break;
				case Command_Loopz :{NewReg->cx--; condition = NewFlags.ZF && NewReg->cx != 0;} break;
				case Command_Loopnz:{NewReg->cx--; condition = !NewFlags.ZF && NewReg->cx != 0;} break;
				case Command_Jcxz  :{ ASSERT(0); } break;
			}
			if (condition)
			{
				NewReg->ip += offset;
			}
			offset += inst.size;
			printf("$%s%d", (offset>=0)?"+":"", offset);
		}
	}
	printf(" ; ");
	
	{
		instruction_clocks clocks = EstimateClocks(inst);
		
		b32 inst_address_is_odd = false;
		for (i32 i = 0; i < inst.OperandCount; i++)
		{
			inst_address_is_odd += inst.Operand[i].UnalignedAddress;
		}
		b32 simulating_8088 = true;//
		b32 transfer_penalty = (simulating_8088 || inst_address_is_odd) && inst.Wide;
		
		u32 clocks_to_add = clocks.Clocks + clocks.EAClocks + (transfer_penalty?clocks.Transfers*4:0);
		*total_clocks = *total_clocks + clocks_to_add;
		printf("Clocks: +%d = %d", clocks_to_add, *total_clocks);
		
		
		if ((transfer_penalty && clocks.Transfers) || clocks.EAClocks)
		{
			printf(" (%d", clocks.Clocks);
			if (clocks.EAClocks)
			{
				printf("+ %dea", clocks.EAClocks);
			}
			if ((simulating_8088 && clocks.Transfers) || inst_address_is_odd)
			{
				printf("+ %dp", clocks.Transfers*4);
			}
			printf(")");
		}
		
		
		printf(" | ");
	}
	PrintStateDiff(OldReg, OldFlags, *NewReg, NewFlags);
}

int main(int arg_count, char **args)
{
	char *dump_file_name = (char*)"build\\memory_dump.data";
	char *bin_file_name = args[1];
	if (arg_count < 2)
	{
		bin_file_name = (char*)"test\\listing_0048_ip_register";
	}
	
	FILE *bin_file = fopen(bin_file_name, "rb");
	if (bin_file == 0)
	{
		printf("error: can't open file\n");
		return 1;
	}
	
	
	fseek(bin_file, 0, SEEK_END);
	size_t bin_file_size = ftell(bin_file);
	fseek(bin_file, 0, SEEK_SET);
	
	registers Registers = {};
	flags Flags = {};
	b32 execute_commands = true;
	u32 total_clocks = 0;
	
	i8 memory[MEGABYTES(1)]{};
	int read_result = Read(&memory, bin_file_size, 1, bin_file);
	ASSERT(read_result);

	//printf("bits 16 ; %i\n", line_counter++);
	u8 first_byte;
	char second_byte;
	instruction *inst;
	
	printf("--- %s execution ---\n", bin_file_name);
	
	u32 limit = 99999;
	while (Registers.ip < bin_file_size && limit--)
	{
		first_byte = memory[Registers.ip];
		char temp_buffer[256]{};
		char final_buffer[256]{};
		bytes = 1;
		int str_len = 0;
		bool lock_prefix = false;
		segment_override[0] = 0;
		instruction inst = {};
		
		b32 found = false;
		for (i32 InstIndex = 0; InstIndex < ARRAY_LENGTH(InstructionTable); InstIndex++)
		{
			if (MatchAndRead(&inst, memory, &Registers, InstructionTable[InstIndex]))
			{
				// execute
				registers OldReg = Registers;
				flags OldFlags = Flags;
				Registers.ip += inst.size;
				found = true;
				
				if (inst.CommandType >= Command_Mov && inst.CommandType <= Command_Cmp)
				{
					u8 *src_dest[2] = {};
					for (i32 i = 0; i < ARRAY_LENGTH(src_dest); i++)
					{
						if (inst.Operand[i].Type == Operand_Register)
						{
							src_dest[i] = &Registers.memory[inst.Operand[i].RegInfo.offset];
						}
						else if (inst.Operand[i].Type == Operand_Immediate)
						{

							src_dest[i] = (u8*)&inst.Operand[i].value;
		
						}
						else if (inst.Operand[i].Type == Operand_EffectiveAddress)
						{
							u32 offset = ReadRegisterOffset(Registers, inst.Operand[i].RegInfo.offset) + inst.Operand[i].value;
							src_dest[i] = (u8*)memory + offset;
							inst.Operand[i].UnalignedAddress = offset & 1;
						}
					}
					if (execute_commands)
					{
						PerformOperation(inst.CommandType, (i8*)src_dest[0], (i8*)src_dest[1], inst.Wide, inst.Sign, &Flags);
					}
				}
				else if (inst.CommandType >= Command_Jo && inst.CommandType <= Command_Jcxz)
				{
					
				}
				else
				{
					printf("ERROR: instruction not implemented\n");
				}
				
				
				PrintCommand(inst, OldReg, OldFlags, &Registers, Flags, &total_clocks);
				break;
			}
		}
		
		if (!found)
		{
			printf("ERROR: instruction not recognized\n");
			break;
		}
		
	}

	PrintNonZero(Registers, Flags);
	
	FILE *dump_file = fopen(dump_file_name, "wb");
	read_result = fwrite(memory, MEGABYTES(1), 1, dump_file);
	ASSERT(read_result);
	
	return 0;
}
