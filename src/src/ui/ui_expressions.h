/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef UI_EXPRESSIONS_H
#define UI_EXPRESSIONS_H

enum expDataType
{
	VAL_INT = 0,
	VAL_FLOAT = 1,
	VAL_STRING = 2
};

union operandInternalDataUnion
{
	int intVal;
	float floatVal;
	const char *string;
};

struct Operand
{
	expDataType dataType;
	operandInternalDataUnion internals;
};

enum operationEnum
{
	OP_NOOP = 0,
	OP_RIGHTPAREN = 1,
	OP_MULTIPLY = 2,
	OP_DIVIDE = 3,
	OP_MODULUS = 4,
	OP_ADD = 5,
	OP_SUBTRACT = 6,
	OP_NOT = 7,
	OP_LESSTHAN = 8,
	OP_LESSTHANEQUALTO = 9,
	OP_GREATERTHAN = 10,
	OP_GREATERTHANEQUALTO = 11,
	OP_EQUALS = 12,
	OP_NOTEQUAL = 13,
	OP_AND = 14,
	OP_OR = 15,
	OP_LEFTPAREN = 16,
	OP_COMMA = 17,
	OP_BITWISEAND = 18,
	OP_BITWISEOR = 19,
	OP_BITWISENOT = 20,
	OP_BITSHIFTLEFT = 21,
	OP_BITSHIFTRIGHT = 22,
	OP_SIN = 23,
	OP_FIRSTFUNCTIONCALL = 23,
	NUM_OPERATORS = 97
};

enum entryType_e
{
	EET_OPERATOR = 0,
	EET_OPERAND = 1
};

union entryInternalData
{
	int op;
	Operand operand;
};

struct expressionEntry
{
	int type;
	entryInternalData data;
};

struct statement_s
{
	int numEntries;
	expressionEntry **entries;
};

void Expression_Free( statement_s *statement );
bool Expression_Read( int handle, statement_s *statement, int maxTokens );

#endif
