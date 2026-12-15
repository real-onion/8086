#pragma once

enum command_type : u32
{
	Command_Null = 0,
	Command_Mov,
	Command_Add,
	Command_Sub,
	Command_Cmp,
	
	Command_Mul,
	Command_Div,
	Command_Adc,
	Command_And,
	Command_Sbb,
	Command_Or,
	Command_Xor,
	
	Command_Jo    ,
	Command_Jno   ,
	Command_Jb    ,
	Command_Jnb   ,
	Command_Je    ,
	Command_Jne   ,
	Command_Jbe   ,
	Command_Jnbe  ,
	Command_Js    ,
	Command_Jns   ,
	Command_Jp    ,
	Command_Jnp   ,
	Command_Jl    ,
	Command_Jnl   ,
	Command_Jle   ,
	Command_Jnle  ,
	Command_Loop  ,
	Command_Loopz ,
	Command_Loopnz,
	Command_Jcxz  ,
};

enum operand_type : u32
{
	Operand_Null,
	Operand_Immediate,
	// Operand_ImmediateUInt;
	// Operand_ImmediateU8;
	// Operand_ImmediateI8;
	// Operand_ImmediateU16;
	// Operand_ImmediateI16;
	Operand_Register,
	Operand_RegisterOrMemory,
	Operand_EffectiveAddress,
	Operand_RelativeAddress,
};

struct register_info
{
	char *name;
	char *whole_name;
	int offset;
};

struct operand
{
	operand_type Type;
	i32 value;
	register_info RegInfo;
	b32 UnalignedAddress;
};

union flags
{
	struct
	{
		// Control Flags
		u8 TF; // Trap
		u8 DF; // Direction
		u8 IF; // Interrupt-Enable
		
		// Status Flags
		u8 OF; // Overflow
		u8 SF; // Sign
		u8 ZF; // Zero
		u8 AF; // Auxiliary Carry
		u8 PF; // Parity
		u8 CF; // Carry
	};
	u8 memory[9];
};

union registers
{
	struct
	{
		u16 ax;
		u16 bx;
		u16 cx;
		u16 dx;
		u16 sp;
		u16 bp;
		u16 si;
		u16 di;
		
		u16 cs;
		u16 ds;
		u16 ss;
		u16 es;
		u16 ip;
	};
	struct
	{
		u8 ah;
		u8 al;
		u8 bh;
		u8 bl;
		u8 ch;
		u8 cl;
		u8 dh;
		u8 dl;
	};
	u8 memory[2*13];
};

struct instruction
{
	u32 size;
	
	int str_len;
	char *str;
	bool has_label;
	int label_num;
	int line_counter;
	int address;
	bool lock_prefix;
	
	command_type CommandType;
	u32 OperandCount;
	operand Operand[2];
	int Wide;
	int Mod;
	int Reg;
	int R_m;
	int Dest;
	int Sign;
};

enum token_type : u32
{
	TOKEN_NULL = 0,
	TOKEN_BITS,
	TOKEN_MOD,
	TOKEN_REG,
	TOKEN_R_M,
	TOKEN_WIDE_BIT,
	TOKEN_SIGN_BIT,
	TOKEN_DEST_BIT,
	TOKEN_SR,
	TOKEN_DISP,
	TOKEN_DATA,
	TOKEN_IP_INC_8BIT,
};

#define BITS(bits) 	{TOKEN_BITS, sizeof(#bits)-1, 0b##bits}
#define MOD 		{TOKEN_MOD, 2}
#define REG 		{TOKEN_REG, 3}
#define R_M 		{TOKEN_R_M, 3}
#define WIDE_BIT 	{TOKEN_WIDE_BIT, 1}
#define SIGN_BIT 	{TOKEN_SIGN_BIT, 1}
#define DEST_BIT 	{TOKEN_DEST_BIT, 1}
#define SR 			{TOKEN_SR, 2}
#define DISP 		{TOKEN_DISP}
#define ADDR 		{TOKEN_ADDR}
#define DATA 		{TOKEN_DATA}
#define IP_INC 		{TOKEN_IP_INC_8BIT}

#define IMPLICIT_DEST_BIT 	{TOKEN_DEST_BIT, 0, 1}

struct token
{
	token_type Type;
	u32 BitsToRead;
	u32 Value;
};

struct token_array
{
	command_type Command;
	token Elem[16]; 
};

token_array InstructionTable[] =
{
	{Command_Mov, {BITS(100010), DEST_BIT, WIDE_BIT, MOD, REG, R_M, DISP}},
	{Command_Mov, {BITS(1100011), WIDE_BIT, MOD, BITS(000), R_M, DISP, DATA}},
	{Command_Mov, {BITS(1011), WIDE_BIT, REG, DATA, IMPLICIT_DEST_BIT}},
	
	{Command_Add, {BITS(000000), DEST_BIT, WIDE_BIT, MOD, REG, R_M, DISP}},
	{Command_Add, {BITS(100000), SIGN_BIT, WIDE_BIT, MOD, BITS(000), R_M, DISP, DATA}},
	
	{Command_Sub, {BITS(001010), DEST_BIT, WIDE_BIT, MOD, REG, R_M, DISP}},
	{Command_Sub, {BITS(100000), SIGN_BIT, WIDE_BIT, MOD, BITS(101), R_M, DISP, DATA}},
	
	{Command_Cmp, {BITS(001110), DEST_BIT, WIDE_BIT, MOD, REG, R_M, DISP}},
	{Command_Cmp, {BITS(100000), SIGN_BIT, WIDE_BIT, MOD, BITS(111), R_M, DISP, DATA}},
	
	{Command_Je   , {BITS(01110100), IP_INC}},
	{Command_Jl   , {BITS(01111100), IP_INC}},
	{Command_Jle  , {BITS(01111110), IP_INC}},
	{Command_Jb   , {BITS(01110010), IP_INC}},
	{Command_Jbe  , {BITS(01110110), IP_INC}},
	{Command_Jp   , {BITS(01111010), IP_INC}},
	{Command_Jo   , {BITS(01110000), IP_INC}},
	{Command_Js   , {BITS(01111000), IP_INC}},
	{Command_Jne  , {BITS(01110101), IP_INC}},
	{Command_Jnl  , {BITS(01111101), IP_INC}},
	{Command_Jnle , {BITS(01111111), IP_INC}},
	{Command_Jnb  , {BITS(01110011), IP_INC}},
	{Command_Jnbe , {BITS(01110111), IP_INC}},
	{Command_Jnp  , {BITS(01111011), IP_INC}},
	{Command_Jno  , {BITS(01110001), IP_INC}},
	{Command_Jns  , {BITS(01111001), IP_INC}},
	{Command_Loop , {BITS(11100010), IP_INC}},
	{Command_Loopz, {BITS(11100001), IP_INC}},
	{Command_Loopnz, {BITS(11100000), IP_INC}},
	{Command_Jcxz , {BITS(11100011), IP_INC}},
};

#undef BITS
#undef MOD
#undef REG
#undef R_M
#undef WIDE_BIT
#undef SIGN_BIT
#undef SR
#undef DISP
#undef ADDR
#undef DATA

struct instruction_clocks
{
	u32 Clocks;
	u32 EAClocks;
	u32 Transfers;
	// u32 bytes;
};
