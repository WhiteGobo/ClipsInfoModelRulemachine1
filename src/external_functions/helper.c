#include "helper.h"
#include "ClipsInfoModelRulemachine1_number.h"
#include "ClipsInfoModelRulemachine1_time.h"


struct s_RetExtractTruth extract_truth(Environment* env, UDFContext *udfc, unsigned n){
	struct s_RetExtractTruth ret = {0, true};
	UDFValue tmpudf;
	CLIPSValue tmpcv;
	if(!UDFNthArgument(udfc, n, LEXEME_BITS, &tmpudf)){
		ret.err = 1;
		return ret;
	}
	if(tmpudf.lexemeValue == TrueSymbol(env)){
		ret.value = true;
	} else if(tmpudf.lexemeValue == FalseSymbol(env)){
		ret.value = false;
	} else {
		ret.err = 2;
	}
	return ret;
}


Duration UDF_get_nth_as_Duration(Environment *env, UDFContext *udfc, unsigned n){
	Duration ret;
	Literal* lit;
	const char* val;
	lit = UDF_get_nth_as_literal(env, udfc, n);
	val = Literal_get_value(lit);
	if(val == NULL){
		return DURATION_NAN;
	}
	ret = Duration_parse(val);
	free_Literal(lit);
	return ret;
}


DateTime UDF_get_nth_as_DateTime(Environment *env, UDFContext *udfc, unsigned n){
	DateTime ret;
	Literal* lit;
	const char* val;
	lit = UDF_get_nth_as_literal(env, udfc, n);
	val = Literal_get_value(lit);
	if(val == NULL){
		return DATETIME_NOTVALID;
	}
	ret = DateTime_parse(val);
	free_Literal(lit);
	return ret;
}

Time UDF_get_nth_as_Time(Environment *env, UDFContext *udfc, unsigned n){
	Time ret;
	Literal* lit;
	const char* val;
	lit = UDF_get_nth_as_literal(env, udfc, n);
	val = Literal_get_value(lit);
	if(val == NULL){
		return TIME_NOTVALID;
	}
	ret = Time_parse(val);
	free_Literal(lit);
	return ret;
}

Date UDF_get_nth_as_Date(Environment *env, UDFContext *udfc, unsigned n){
	Date ret;
	Literal* lit;
	const char* val;
	lit = UDF_get_nth_as_literal(env, udfc, n);
	val = Literal_get_value(lit);
	if(val == NULL){
		return DATE_NOTVALID;
	}
	ret = Date_parse(val);
	free_Literal(lit);
	return ret;
}

