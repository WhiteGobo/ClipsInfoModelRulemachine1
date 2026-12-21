#pragma once
#include "literals.h"
#include "lexeme.h"
#include "datatype_to_internal_representation.h"

typedef enum {
        LIT_EXT_URI = URI,
        LIT_EXT_BNODE = BNODE,
        LIT_EXT_TYPEDLITERAL = TYPEDLITERAL,
        LIT_EXT_LANGLITERAL = LANGLITERAL,
	LIT_INT_BNODE,
} LITERALTYPE;

typedef struct s_Literal {
	LITERALTYPE t;
	TERMTYPE type;
	union {
		char* value;
		CLIPSLexeme* lexeme;
	};
	union {
		char* suffix;
		Environment* env;
	};
	char* utf8value;
} Literal;
