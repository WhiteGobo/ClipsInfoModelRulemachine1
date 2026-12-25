#include "literals.h"
#include "lexeme.h"
#include "datatype_to_internal_representation.h"
#include "struct_literal.h"
#include "ClipsInfoModelRulemachine1_number.h"
#include "namespace_XS.h"
#include <CIriHelper_N3.h>


Literal* Literal_from_CLIPSValue(Environment* env, CLIPSValue cv){
	if(env == NULL) return NULL;
	Number number;
	switch(cv.header->type){
		case STRING_TYPE:
			return Literal_from_CLIPSString(env, cv.lexemeValue);
		case SYMBOL_TYPE:
			return Literal_from_CLIPSSymbol(env, cv.lexemeValue);
		case INTEGER_TYPE:
			return Literal_from_int(env, cv.integerValue->contents);
		case FLOAT_TYPE:
			return Literal_from_float(env, cv.floatValue->contents);
		case FACT_ADDRESS_TYPE: //no facts that equal literals
		case VOID_TYPE:
			return NULL;
		default:
			WriteString(env, STDERR, "ERROR Literal_from_CLIPSValue not implemented for ");
			WriteCLIPSValue(env, STDERR, &cv);
			WriteString(env, STDERR, "\n");
			return NULL;
	}
}

CLIPSValue Literal_to_CLIPSValue_plain(Environment* env, const Literal* x){
	CLIPSValue ret;
	const char* value;
	CLIPSValue void_value = {.voidValue = VoidConstant(env)};
	Func_CLIPSValueFromLiteralValue* gen;
	if(x == NULL){
		return void_value;
	}

	switch(x->type){
		case URI:
			return CLIPSValue_from_iri(env, x->value);
		case LANGLITERAL:
			return CLIPSValue_from_langliteral(env, x->value, x->suffix);
		case TYPEDLITERAL:
			gen = CLIPSValue_from_any;
			//value = Literal_get_utf8_value(x);
			return gen(env, x->value, x->suffix);
		case BNODE:
			if (x->env != env){
				WriteString(env, STDERR, "ERROR Literal_to_CLIPSValue ");
				WriteLiteral(env, STDERR, x);
				WriteString(env, STDERR, "\n");
				return void_value;
			}
			ret.lexemeValue = x->lexeme;
			return ret;
	}
	fprintf(stderr, "Literal_to_CLIPSValue not implemented\n");
	return void_value;
}

CLIPSValue Literal_to_CLIPSValue(Environment* env, const Literal* x){
	CLIPSValue ret;
	CLIPSValue void_value = {.voidValue = VoidConstant(env)};
	const char* value;
	Func_CLIPSValueFromLiteralValue* gen;
	if(x == NULL){
		return void_value;
	}

	switch(x->type){
		case URI:
			return CLIPSValue_from_iri(env, x->value);
		case LANGLITERAL:
			return CLIPSValue_from_langliteral(env, x->value, x->suffix);
		case TYPEDLITERAL:
			gen =get_literal_generator_from_datatype(env, x->suffix);
			//value = Literal_get_utf8_value(x);
			//return gen(env, value, x->suffix);
			return gen(env, x->value, x->suffix);
		case BNODE:
			if (x->env != env){
				WriteString(env, STDERR, "ERROR Literal_to_CLIPSValue ");
				WriteLiteral(env, STDERR, x);
				WriteString(env, STDERR, "\n");
				return void_value;
			}
			ret.lexemeValue = x->lexeme;
			return ret;
	}
	fprintf(stderr, "Literal_to_CLIPSValue not implemented\n");
	return void_value;
}


bool Literal_equal(const Literal* x, const Literal* y){
	//TODO datatype NULL is equal to string i think
	if (x == NULL) return false;
	if (y == NULL) return false;
	if (x->value == NULL) return false;
	if (y->value == NULL) return false;
	if (x->type != y->type) return false;
	if (0 != strcmp(x->value, y->value)){
		return false;
	}
	if (x->suffix == NULL){
		return y->suffix == NULL;
	} else {
		if (y->suffix == NULL){
			return false;
		}
		return 0 == strcmp(x->suffix, y->suffix);
	}
}

Literal* Literal_new_langliteral(const char* value, const char* lang){
	Literal* ret;
	char *n3value_1 = utf8_to_n3(value, strlen(value));
	char *n3value_2 = encode_additional_characters_in_n3(n3value_1, "@^");
	if (n3value_2 == NULL){
		free(n3value_1);
		return NULL;
	}
	ret = Literal_new_langliteral_from_n3(n3value_2, lang);
	free(n3value_1);
	free(n3value_2);
	return ret;
}

Literal* Literal_new_langliteral_from_n3(const char* value, const char* lang){
	Literal* ret;
	if (value == NULL) return NULL;
	ret = malloc(sizeof(Literal));
	if (ret == NULL) return NULL;
	ret->t = LIT_EXT_LANGLITERAL;
	//ret->value = utf8_to_n3(value, strlen(value));
	ret->value = malloc(strlen(value) + 1);
	strcpy(ret->value, value);
	if (lang == NULL){
		ret->suffix = NULL;
	} else {
		ret->suffix = malloc(strlen(lang) + 1);
		strcpy(ret->suffix, lang);
	}
	ret->utf8value = NULL;
	ret->type = LANGLITERAL;
	return ret;
}

Literal* Literal_new_from_n3(const char* value, const char* datatype){
	Literal* ret;
	if (value == NULL) return NULL;
	ret = malloc(sizeof(Literal));
	if (ret == NULL) return NULL;
	ret->t = LIT_EXT_TYPEDLITERAL;
	ret->value = malloc(strlen(value) + 1);
	strcpy(ret->value, value);
	//ret->value = utf8_to_n3(value, strlen(value));
	if (datatype == NULL){
		ret->suffix = NULL;
	} else {
		ret->suffix = malloc(strlen(datatype) + 1);
		strcpy(ret->suffix, datatype);
	}
	ret->utf8value = NULL;
	ret->type = TYPEDLITERAL;
	return ret;
}

Literal* Literal_new(const char* value, const char* datatype){
	Literal* ret;
	char *n3value_1 = utf8_to_n3(value, strlen(value));
	char *n3value_2 = encode_additional_characters_in_n3(n3value_1, "@^");
	if (n3value_2 == NULL){
		free(n3value_1);
		return NULL;
	}
	ret = Literal_new_from_n3(n3value_2, datatype);
	free(n3value_1);
	free(n3value_2);
	return ret;
}


Literal* Literal_new_iri(const char* x, size_t l){
	if(x == NULL) return NULL;
	Literal* ret;
	if(l == 0){
		l = strlen(x);
	}
	ret = malloc(sizeof(Literal));
	if (ret == NULL){
		fprintf(stderr, "CRITICAL ERROR: malloc failed\n");
		return NULL;
	}
	ret->t = LIT_EXT_URI;
	ret->type = URI;
	ret->suffix = NULL;
	ret->value = malloc(l +1);
	if (ret->value == NULL){
		fprintf(stderr, "CRITICAL ERROR: malloc failed\n");
		return NULL;
	}
	memcpy(ret->value, x, l);
	ret->value[l] = '\0';
	ret->utf8value = NULL;
	return ret;
}



Literal* Literal_cast(const Literal* orig, const char* datatype){
	if (orig == NULL) return NULL;
	return Literal_new(orig->value, datatype);
}


bool Literal_check_datatype(const Literal* x, const char* datatype){
	//TODO instead project to atomic type and then check facets
	//as described in `https://www.w3.org/TR/xmlschema11-2/'`_
	const char *atomic_datatype_literal;
	if (x == NULL) return false;
	switch(x->t){
		case LIT_INT_BNODE:
		case LIT_EXT_URI:
		case LIT_EXT_BNODE:
			return false;
		case LIT_EXT_TYPEDLITERAL:
			atomic_datatype_literal = x->suffix;
			break;
		case LIT_EXT_LANGLITERAL:
			atomic_datatype_literal = NULL;//XS:string
			break;
	}
	if (datatype == NULL){
	       	return atomic_datatype_literal == NULL;
	} else if (atomic_datatype_literal == NULL){
		return 0 == strcmp(_XS_string_, datatype);
	} else {
		return 0 == strcmp(atomic_datatype_literal, datatype);
	}
}


void free_Literal(Literal* x){
	if(x == NULL) return;
	switch(x->type){
		case URI:
		case TYPEDLITERAL:
		case LANGLITERAL:
			free(x->value);
			free(x->suffix);
			break;
		case BNODE:
			ReleaseLexeme(x->env, x->lexeme);
			break;
	}
	free(x->utf8value);
	free(x);
}

static const char* Literal_term_get_value(Literal *x){
	return x->value;
}

static const char* Literal_lexeme_get_value(Literal *x){
	return x->lexeme->contents + 2;
}

const char* Literal_get_value(Literal* x){
	if (x == NULL) return NULL;
	switch(x->t){
		case LIT_INT_BNODE:
			return x->lexeme->contents + 2;
		case LIT_EXT_URI:
		case LIT_EXT_BNODE:
		case LIT_EXT_TYPEDLITERAL:
		case LIT_EXT_LANGLITERAL:
			return x->value;
	}
}

const char* Literal_get_utf8_value(Literal* x){
	if (x == NULL) return NULL;
	switch(x->t){
		case LIT_INT_BNODE:
			return x->lexeme->contents + 2;
		case LIT_EXT_URI:
		case LIT_EXT_BNODE:
		case LIT_EXT_TYPEDLITERAL:
		case LIT_EXT_LANGLITERAL:
			if(x->utf8value == NULL){
				x->utf8value = n3_to_utf8(x->value);
			}
			return x->utf8value;
	}
}

const char* Literal_get_datatype(Literal* x){
	if (x == NULL) return NULL;
	if (x->type == TYPEDLITERAL){
		return x->suffix;
	} else {
		return NULL;
	} 
}

const char* Literal_get_lang(Literal* x){
	if (x == NULL) return NULL;
	if (x->type == LANGLITERAL){
		return x->suffix;
	} else {
		return NULL;
	} 
}

TERMTYPE Literal_get_type(Literal* x){
	if (x == NULL) return URI;
	return x->type;
}

void WriteLiteral(Environment* env, const char* logicalName, const Literal* x){
	char *tmp;
	if (x == NULL){
		WriteString(env, logicalName, "(NULL)");
		return;
	}
	switch(x->type){
		case URI:
			tmp = malloc(strlen(x->value) + 5);
			sprintf(tmp, "<%s>", x->value);
			break;
		case LANGLITERAL:
			tmp = malloc(strlen(x->value) + strlen(x->suffix) + 8);
			sprintf(tmp, "\"%s\"@%s", x->value, x->suffix);
			break;
		case TYPEDLITERAL:
			tmp = malloc(strlen(x->value) + strlen(x->suffix) + 8);
			sprintf(tmp, "\"%s\"^^%s", x->value, x->suffix);
			break;
		case BNODE:
			tmp = malloc(strlen(x->lexeme->contents) + 4);
			sprintf(tmp, "%s", x->lexeme->contents);
			break;
		default:
			tmp = malloc(20);
			sprintf(tmp, "(unknown)");
			break;
	}
	WriteString(env, logicalName, tmp);
	free(tmp);
}

Environment* Literal_get_environment(Literal* x){
	if (x == NULL){
		return NULL;
	}
	switch(x->type){
		case BNODE:
			return x->env;
		case URI:
		case LANGLITERAL:
		case TYPEDLITERAL:
		default:
			return NULL;
	}
}

void fprintf_Literal(FILE* f, const Literal* x){
	if (x == NULL){
		fprintf(f, "(NULL)");
		return;
	}
	switch(x->type){
		case URI:
			fprintf(f, "<%s>", x->value);
			break;
		case LANGLITERAL:
			fprintf(f, "\"%s\"@%s", x->value, x->suffix);
			break;
		case TYPEDLITERAL:
			fprintf(f, "\"%s\"^^%s", x->value, x->suffix);
			break;
		case BNODE:
			fprintf(f, "%s", x->lexeme->contents);
			break;
	}
}


Literal* Literal_from_int(Environment*, int64_t x){
	char tmp[100];
	sprintf(tmp, "%d", x);
	return Literal_new(tmp, _XS_integer_);
}

Literal* Literal_from_float(Environment*, double x){
	char tmp[100];
	sprintf(tmp, "%f", x);
	return Literal_new(tmp, _XS_double_);
}
