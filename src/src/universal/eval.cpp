/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "eval.h"

static char s_precedence[EVAL_OP_COUNT] =
{
	99, 0, 3, 2, 11, 11, 13, 13,
	12, 12, 12, 10, 10, 13, 7, 5,
	6, 13, 2, 1, 8, 8, 9, 9,
	9, 9
};

static bool s_rightToLeft[EVAL_OP_COUNT] =
{
	false, false, true, true, false, false, true, true,
	false, false, false, false, false, true, false, false,
	false, true, false, false, false, false, false, false,
	false, false
};

static int s_operandsNeeded[EVAL_OP_COUNT] =
{
	1, -1, 2, 0, 1, 1, 0, 0,
	1, 1, 1, 1, 1, 0, 1, 1,
	1, 0, 1, 1, 1, 1, 1, 1,
	1, 1
};

/*
=============
Eval_PrepareBinaryOpSameType
=============
*/
static void Eval_PrepareBinaryOpSameType( Eval *eval )
{
	if ( eval->valStackPos < 2 )
		throw "missing operand (for example, 'a + ' or ' / b')";
	if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_STRING || eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_STRING )
		throw "operation not valid on strings";
	if ( eval->valStack[eval->valStackPos - 2].type != eval->valStack[eval->valStackPos - 1].type )
	{
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_INT )
		{
			eval->valStack[eval->valStackPos - 2].u.d = (double)eval->valStack[eval->valStackPos - 2].u.i;
			eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_DOUBLE;
		}
		else
		{
			eval->valStack[eval->valStackPos - 1].u.d = (double)eval->valStack[eval->valStackPos - 1].u.i;
			eval->valStack[eval->valStackPos - 1].type = EVAL_VALUE_DOUBLE;
		}
	}
}

/*
=============
Eval_PrepareBinaryOpIntegers
=============
*/
static void Eval_PrepareBinaryOpIntegers( Eval *eval )
{
	if ( eval->valStackPos < 2 )
		throw "missing operand (for example, 'a + ' or ' / b')";
	if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_STRING || eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_STRING )
		throw "operation not valid on strings";
	if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
	{
		eval->valStack[eval->valStackPos - 2].u.i = (int)eval->valStack[eval->valStackPos - 2].u.d;
		eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
	}
	if ( eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_DOUBLE )
	{
		eval->valStack[eval->valStackPos - 1].u.i = (int)eval->valStack[eval->valStackPos - 1].u.d;
		eval->valStack[eval->valStackPos - 1].type = EVAL_VALUE_INT;
	}
}

/*
=============
Eval_PrepareBinaryOpBoolean
=============
*/
static void Eval_PrepareBinaryOpBoolean( Eval *eval )
{
	if ( eval->valStackPos < 2 )
		throw "missing operand (for example, 'a + ' or ' / b')";
	if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_STRING || eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_STRING )
		throw "operation not valid on strings";
	if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
	{
		eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.d != 0.0;
		eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
	}
	else
	{
		eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.i != 0;
	}
	if ( eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_DOUBLE )
	{
		eval->valStack[eval->valStackPos - 1].u.i = eval->valStack[eval->valStackPos - 1].u.d != 0.0;
		eval->valStack[eval->valStackPos - 1].type = EVAL_VALUE_INT;
	}
	else
	{
		eval->valStack[eval->valStackPos - 1].u.i = eval->valStack[eval->valStackPos - 1].u.i != 0;
	}
}

bool Eval_AnyMissingOperands( const Eval *eval )
{
	int opIndex;
	int valuesNeeded;

	valuesNeeded = 1;
	for ( opIndex = 0; opIndex < eval->opStackPos; opIndex++ )
		valuesNeeded += s_operandsNeeded[eval->opStack[opIndex]];
	if ( valuesNeeded != eval->valStackPos )
		return true;
	return false;
}

static bool Eval_EvaluationStep( Eval *eval )
{
	int choice;
	double quotient;

	if ( !eval->opStackPos )
		return false;

	eval->opStackPos--;
	if ( eval->opStack[eval->opStackPos] == EVAL_OP_LPAREN )
		return true;
	if ( eval->opStack[eval->opStackPos] == EVAL_OP_QUESTION )
		throw "found '?' with no following ':' in expression of type 'a ? b : c'";
	if ( !eval->valStackPos )
		throw "missing operand (for example, 'a + ' or ' / b')";

	switch ( eval->opStack[eval->opStackPos] )
	{
	case EVAL_OP_UNARY_MINUS:
		if ( eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_INT )
			eval->valStack[eval->valStackPos - 1].u.i = -eval->valStack[eval->valStackPos - 1].u.i;
		else if ( eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_DOUBLE )
			eval->valStack[eval->valStackPos - 1].u.d = -eval->valStack[eval->valStackPos - 1].u.d;
		else
			throw "cannot negate strings";
		break;
	case EVAL_OP_LOGICAL_NOT:
		if ( eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_DOUBLE )
			eval->valStack[eval->valStackPos - 1].u.i = eval->valStack[eval->valStackPos - 1].u.d == 0.0;
		else if ( eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_INT )
			eval->valStack[eval->valStackPos - 1].u.i = !eval->valStack[eval->valStackPos - 1].u.i;
		else
			throw "cannot logical invert strings";
		eval->valStack[eval->valStackPos - 1].type = EVAL_VALUE_INT;
		break;
	case EVAL_OP_BITWISE_NOT:
		if ( eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_DOUBLE )
		{
			eval->valStack[eval->valStackPos - 1].u.i = (int)eval->valStack[eval->valStackPos - 1].u.d;
			eval->valStack[eval->valStackPos - 1].type = EVAL_VALUE_INT;
		}
		else if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_STRING )
		{
			throw "cannot bitwise invert strings";
		}
		eval->valStack[eval->valStackPos - 1].u.i = ~eval->valStack[eval->valStackPos - 1].u.i;
		break;
	case EVAL_OP_UNARY_PLUS:
		break;
	case EVAL_OP_PLUS:
		if ( eval->valStackPos >= 2 && eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_STRING && eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_STRING )
		{
			int length[2];
			length[0] = (int)strlen( eval->valStack[eval->valStackPos - 2].u.s );
			length[1] = (int)strlen( eval->valStack[eval->valStackPos - 1].u.s );
			char *string = (char *)malloc( length[0] + length[1] + 1 );
			memcpy( string, eval->valStack[eval->valStackPos - 2].u.s, length[0] );
			memcpy( string + length[0], eval->valStack[eval->valStackPos - 1].u.s, length[1] + 1 );
			free( eval->valStack[eval->valStackPos - 2].u.s );
			free( eval->valStack[eval->valStackPos - 1].u.s );
			eval->valStack[eval->valStackPos - 2].u.s = string;
			eval->valStackPos--;
			break;
		}
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
			eval->valStack[eval->valStackPos - 2].u.d += eval->valStack[eval->valStackPos - 1].u.d;
		else
			eval->valStack[eval->valStackPos - 2].u.i += eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_MINUS:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
			eval->valStack[eval->valStackPos - 2].u.d -= eval->valStack[eval->valStackPos - 1].u.d;
		else
			eval->valStack[eval->valStackPos - 2].u.i -= eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_MULTIPLY:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
			eval->valStack[eval->valStackPos - 2].u.d *= eval->valStack[eval->valStackPos - 1].u.d;
		else
			eval->valStack[eval->valStackPos - 2].u.i *= eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_DIVIDE:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
		{
			if ( eval->valStack[eval->valStackPos - 1].u.d == 0.0 )
				throw "divide by zero";
			eval->valStack[eval->valStackPos - 2].u.d /= eval->valStack[eval->valStackPos - 1].u.d;
		}
		else
		{
			if ( !eval->valStack[eval->valStackPos - 1].u.i )
				throw "divide by zero";
			eval->valStack[eval->valStackPos - 2].u.i /= eval->valStack[eval->valStackPos - 1].u.i;
		}
		eval->valStackPos--;
		break;
	case EVAL_OP_MODULUS:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
		{
			if ( eval->valStack[eval->valStackPos - 1].u.d == 0.0 )
				throw "divide by zero";
			quotient = floor( eval->valStack[eval->valStackPos - 2].u.d / eval->valStack[eval->valStackPos - 1].u.d );
			eval->valStack[eval->valStackPos - 2].u.d = eval->valStack[eval->valStackPos - 2].u.d - quotient * eval->valStack[eval->valStackPos - 1].u.d;
		}
		else
		{
			if ( !eval->valStack[eval->valStackPos - 1].u.i )
				throw "divide by zero";
			eval->valStack[eval->valStackPos - 2].u.i %= eval->valStack[eval->valStackPos - 1].u.i;
		}
		eval->valStackPos--;
		break;
	case EVAL_OP_LSHIFT:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
			eval->valStack[eval->valStackPos - 2].u.d *= pow( 2.0, eval->valStack[eval->valStackPos - 1].u.d );
		else
			eval->valStack[eval->valStackPos - 2].u.i <<= eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_RSHIFT:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
			eval->valStack[eval->valStackPos - 2].u.d *= pow( 2.0, -eval->valStack[eval->valStackPos - 1].u.d );
		else
			eval->valStack[eval->valStackPos - 2].u.i >>= eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_BITWISE_AND:
		Eval_PrepareBinaryOpIntegers( eval );
		eval->valStack[eval->valStackPos - 2].u.i &= eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_BITWISE_OR:
		Eval_PrepareBinaryOpIntegers( eval );
		eval->valStack[eval->valStackPos - 2].u.i |= eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_BITWISE_XOR:
		Eval_PrepareBinaryOpIntegers( eval );
		eval->valStack[eval->valStackPos - 2].u.i ^= eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_LOGICAL_AND:
		Eval_PrepareBinaryOpBoolean( eval );
		eval->valStack[eval->valStackPos - 2].u.i &= eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_LOGICAL_OR:
		Eval_PrepareBinaryOpBoolean( eval );
		eval->valStack[eval->valStackPos - 2].u.i |= eval->valStack[eval->valStackPos - 1].u.i;
		eval->valStackPos--;
		break;
	case EVAL_OP_EQUALS:
		if ( eval->valStackPos >= 2 && eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_STRING && eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_STRING )
		{
			bool equal = !_stricmp( eval->valStack[eval->valStackPos - 2].u.s, eval->valStack[eval->valStackPos - 1].u.s );
			free( eval->valStack[eval->valStackPos - 2].u.s );
			free( eval->valStack[eval->valStackPos - 1].u.s );
			eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
			eval->valStack[eval->valStackPos - 2].u.i = equal;
			eval->valStackPos--;
			break;
		}
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.d == eval->valStack[eval->valStackPos - 1].u.d;
			eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
		}
		else
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.i == eval->valStack[eval->valStackPos - 1].u.i;
		}
		eval->valStackPos--;
		break;
	case EVAL_OP_NOT_EQUALS:
		if ( eval->valStackPos >= 2 && eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_STRING && eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_STRING )
		{
			bool equal = !_stricmp( eval->valStack[eval->valStackPos - 2].u.s, eval->valStack[eval->valStackPos - 1].u.s );
			free( eval->valStack[eval->valStackPos - 2].u.s );
			free( eval->valStack[eval->valStackPos - 1].u.s );
			eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
			eval->valStack[eval->valStackPos - 2].u.i = !equal;
			eval->valStackPos--;
			break;
		}
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.d != eval->valStack[eval->valStackPos - 1].u.d;
			eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
		}
		else
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.i != eval->valStack[eval->valStackPos - 1].u.i;
		}
		eval->valStackPos--;
		break;
	case EVAL_OP_LESS:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.d < eval->valStack[eval->valStackPos - 1].u.d;
			eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
		}
		else
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.i < eval->valStack[eval->valStackPos - 1].u.i;
		}
		eval->valStackPos--;
		break;
	case EVAL_OP_LESS_EQUAL:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.d <= eval->valStack[eval->valStackPos - 1].u.d;
			eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
		}
		else
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.i <= eval->valStack[eval->valStackPos - 1].u.i;
		}
		eval->valStackPos--;
		break;
	case EVAL_OP_GREATER:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.d > eval->valStack[eval->valStackPos - 1].u.d;
			eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
		}
		else
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.i > eval->valStack[eval->valStackPos - 1].u.i;
		}
		eval->valStackPos--;
		break;
	case EVAL_OP_GREATER_EQUAL:
		Eval_PrepareBinaryOpSameType( eval );
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_DOUBLE )
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.d >= eval->valStack[eval->valStackPos - 1].u.d;
			eval->valStack[eval->valStackPos - 2].type = EVAL_VALUE_INT;
		}
		else
		{
			eval->valStack[eval->valStackPos - 2].u.i = eval->valStack[eval->valStackPos - 2].u.i >= eval->valStack[eval->valStackPos - 1].u.i;
		}
		eval->valStackPos--;
		break;
	case EVAL_OP_COLON:
		if ( eval->valStackPos < 3 )
			throw "missing operand (for example, 'a + ' or ' / b')";
		if ( eval->valStack[eval->valStackPos - 3].type == EVAL_VALUE_DOUBLE )
			choice = eval->valStack[eval->valStackPos - 3].u.d != 0.0 ? -2 : -1;
		else if ( eval->valStack[eval->valStackPos - 3].type == EVAL_VALUE_INT )
			choice = eval->valStack[eval->valStackPos - 3].u.i != 0 ? -2 : -1;
		else
			throw "can only switch on numbers";
		if ( eval->valStack[eval->valStackPos - 2].type == EVAL_VALUE_STRING && eval->valStack[eval->valStackPos - 1].type == EVAL_VALUE_STRING )
			free( eval->valStack[eval->valStackPos + 1 - choice].u.s );
		else
			Eval_PrepareBinaryOpSameType( eval );
		eval->valStack[eval->valStackPos - 3] = eval->valStack[eval->valStackPos + choice];
		eval->valStackPos -= 2;
		eval->opStackPos--;
		break;
	default:
		return false;
	}
	return true;
}

/*
=============
Eval_PushOperator
=============
*/
bool Eval_PushOperator( Eval *eval, EvalOperatorType op )
{
	char precedence;
	bool lowerPrecedence;
	bool sameGroup;

	if ( s_precedence[op] < 0 )
		return false;

	if ( op == EVAL_OP_RPAREN )
	{
		if ( !eval->parenCount )
			return false;
	}
	else if ( op == EVAL_OP_LPAREN )
	{
		if ( eval->valStackPos && !eval->pushedOp )
			return false;
		eval->parenCount++;
	}
	else if ( op == EVAL_OP_PLUS )
	{
		if ( !eval->valStackPos || eval->pushedOp )
			op = EVAL_OP_UNARY_PLUS;
	}
	else if ( op == EVAL_OP_MINUS )
	{
		if ( !eval->valStackPos || eval->pushedOp )
			op = EVAL_OP_UNARY_MINUS;
	}

	precedence = s_precedence[op];
	while ( eval->opStackPos > 0 )
	{
		lowerPrecedence = s_precedence[eval->opStack[eval->opStackPos - 1]] > precedence;
		sameGroup = s_precedence[eval->opStack[eval->opStackPos - 1]] == precedence && !s_rightToLeft[eval->opStack[eval->opStackPos - 1]];
		if ( !lowerPrecedence && !sameGroup )
			break;
		if ( eval->opStack[eval->opStackPos - 1] == EVAL_OP_LPAREN )
		{
			if ( op != EVAL_OP_RPAREN )
				break;
			eval->parenCount--;
			eval->opStackPos--;
			eval->pushedOp = false;
			return true;
		}
		if ( !Eval_EvaluationStep( eval ) )
			return false;
	}

	if ( op == EVAL_OP_COLON && (!eval->opStackPos || eval->opStack[eval->opStackPos - 1] != EVAL_OP_QUESTION) )
	{
		if ( !eval->parenCount )
			return false;
		throw "found ':' without preceding '?' in expression of type 'a ? b : c'";
	}

	if ( eval->opStackPos == 1024 )
		throw "evaluation stack overflow - expression is too complex";
	eval->opStack[eval->opStackPos] = op;
	eval->opStackPos++;
	eval->pushedOp = true;
	return true;
}

static bool Eval_CanPushValue( Eval *eval )
{
	if ( !eval->valStackPos )
		return true;
	if ( eval->valStackPos == 1024 )
		throw "evaluation stack overflow - expression is too complex";
	return eval->pushedOp;
}

bool Eval_PushInteger( Eval *eval, int value )
{
	if ( !Eval_CanPushValue( eval ) )
		return false;
	eval->valStack[eval->valStackPos].type = EVAL_VALUE_INT;
	eval->valStack[eval->valStackPos].u.i = value;
	++eval->valStackPos;
	eval->pushedOp = false;
	return true;
}

bool Eval_PushNumber( Eval *eval, double value )
{
	if ( !Eval_CanPushValue( eval ) )
		return false;
	eval->valStack[eval->valStackPos].type = EVAL_VALUE_DOUBLE;
	eval->valStack[eval->valStackPos].u.d = value;
	++eval->valStackPos;
	eval->pushedOp = false;
	return true;
}

/*
=============
Eval_Solve
=============
*/
EvalValue Eval_Solve( Eval *eval )
{
	try
	{
		if ( eval->parenCount )
			throw "missing ')'";
		while ( Eval_EvaluationStep( eval ) )
			;
		if ( eval->valStackPos > 1 )
			throw "extra operand (for example, 'a b +')";
		return eval->valStack[0];
	}
	catch ( ... )
	{
		while ( eval->valStackPos > 0 )
		{
			eval->valStackPos--;
			if ( eval->valStack[eval->valStackPos].type == EVAL_VALUE_STRING )
				free( eval->valStack[eval->valStackPos].u.s );
		}
		eval->opStackPos = 0;
		throw;
	}
}

/*
=============
Eval_OperatorForToken
=============
*/
bool Eval_OperatorForToken( const char *text, EvalOperatorType *op )
{
	switch ( text[0] )
	{
	case '(':
		*op = EVAL_OP_LPAREN;
		return true;
	case ')':
		*op = EVAL_OP_RPAREN;
		return true;
	case ':':
		*op = EVAL_OP_COLON;
		return true;
	case '?':
		*op = EVAL_OP_QUESTION;
		return true;
	case '+':
		*op = EVAL_OP_PLUS;
		return true;
	case '-':
		*op = EVAL_OP_MINUS;
		return true;
	case '*':
		*op = EVAL_OP_MULTIPLY;
		return true;
	case '/':
		*op = EVAL_OP_DIVIDE;
		return true;
	case '%':
		*op = EVAL_OP_MODULUS;
		return true;
	case '~':
		*op = EVAL_OP_BITWISE_NOT;
		return true;
	case '^':
		*op = EVAL_OP_BITWISE_XOR;
		return true;
	case '&':
		if ( text[1] == '&' )
		{
			*op = EVAL_OP_LOGICAL_AND;
			return true;
		}
		*op = EVAL_OP_BITWISE_AND;
		return true;
	case '|':
		if ( text[1] == '|' )
		{
			*op = EVAL_OP_LOGICAL_OR;
			return true;
		}
		*op = EVAL_OP_BITWISE_OR;
		return true;
	case '!':
		if ( text[1] == '=' )
		{
			*op = EVAL_OP_NOT_EQUALS;
			return true;
		}
		*op = EVAL_OP_LOGICAL_NOT;
		return true;
	case '=':
		if ( text[1] == '=' )
		{
			*op = EVAL_OP_EQUALS;
			return true;
		}
		return false;
	case '<':
		if ( text[1] == '<' )
		{
			*op = EVAL_OP_LSHIFT;
			return true;
		}
		if ( text[1] == '=' )
		{
			*op = EVAL_OP_LESS_EQUAL;
			return true;
		}
		*op = EVAL_OP_LESS;
		return true;
	case '>':
		if ( text[1] == '>' )
		{
			*op = EVAL_OP_RSHIFT;
			return true;
		}
		if ( text[1] == '=' )
		{
			*op = EVAL_OP_GREATER_EQUAL;
			return true;
		}
		*op = EVAL_OP_GREATER;
		return true;
	default:
		return false;
	}
}
