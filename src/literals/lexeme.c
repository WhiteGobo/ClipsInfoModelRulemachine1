#include "literals.h"
#include "lexeme.h"
#include "ClipsInfoModelRulemachine1_string.h"
#include "namespace_XS.h"

#include "struct_literal.h"

static Literal* Literal_from_bnode(Environment*, CLIPSLexeme*);

Literal* Literal_from_CLIPSString(Environment* env, CLIPSLexeme* x){
	if (x == NULL) return NULL;
	Literal* ret;
	char *ret_value;
	const char *value, *lang=NULL, *type=NULL;
	size_t suffix_length, value_length;
	value_length = 0;
	for(const char* tmp=x->contents; *tmp != '\0'; tmp++){
		if(*tmp == '\\'){
			tmp++;
			value_length++;
		} else if(*tmp == '@'){
			if(tmp[1] != '@'){
				WriteString(env, STDERR, "ERROR ");
				WriteString(env, STDERR, x->contents);
				WriteString(env, STDERR,
						" is broken lang literal\n");
				return NULL;
			}
			lang = tmp+2;
			suffix_length = strlen(lang);
			break;
		} else if (*tmp == '^'){
			if(tmp[1] != '^'){
				WriteString(env, STDERR, "ERROR ");
				WriteString(env, STDERR, x->contents);
				WriteString(env, STDERR,
						" is broken typed literal\n");
				return NULL;
			}
			type = tmp+2;
			suffix_length = strlen(type);
			break;
		}
		value_length++;
	}
	//ret_value = CIMR1_percent_decode(x->contents, value_length);
	ret_value = malloc(value_length+1);
	if (ret_value == NULL){
		return NULL;
	}
	memcpy(ret_value, x->contents, value_length);
	ret_value[value_length] = '\0';

	if(lang != NULL){
		ret = Literal_new_langliteral_from_n3(ret_value, lang);
	} else {
		ret = Literal_new_from_n3(ret_value, type);
	}
	free(ret_value);
	return ret;
}

static Literal* Literal_new_true(){
	return Literal_new("1", _XS_boolean_);
}
static Literal* Literal_new_false(){
	return Literal_new("0", _XS_boolean_);
}

Literal* Literal_from_CLIPSSymbol(Environment* env, CLIPSLexeme* x){
	//TODO move env!=NULL as start condition
	if(x == NULL) return NULL;
	size_t len;
	Literal* ret;

	if(env != NULL){
		if(x == FalseSymbol(env)){
			return Literal_new_false();
		}
		if(x == TrueSymbol(env)){
			return Literal_new_true();
		}
	}
	len = strlen(x->contents);
	if(len < 2){
		return NULL;
	}
	if(x->contents[0] == '<' && x->contents[len-1] == '>'){
		return Literal_new_iri(x->contents + 1, len-2);
	}
	if(x->contents[0] == '_' && x->contents[1] == ':'){
		return Literal_from_bnode(env, x);
	}
	WriteString(env, STDERR, "ERROR Literal_from_CLIPSSymbol: ");
	WriteString(env, STDERR, x->contents);
	WriteString(env, STDERR, " not a Literal\n");
	return NULL;
}


static Literal* Literal_from_bnode(Environment* env, CLIPSLexeme* x){
	Literal* ret;
	ret = malloc(sizeof(Literal));
	if (ret == NULL){
		WriteString(env, STDERR, "CRITICAL ERROR: malloc failed\n");
		return NULL;
	}
	ret->t = LIT_INT_BNODE;
	ret->type = BNODE;
	ret->env = env;
	ret->lexeme = x;
	RetainLexeme(env, x);
	ret->utf8value = NULL;
	return ret;
}
