#include "ClipsInfoModelRulemachine1_number.h"


Number UDF_get_nth_as_Number(Environment* env, UDFContext *udfc, unsigned n){
	RetGetNthAsNumber ret = UDF_get_nth_as_NumberX(env, udfc, n);
	return ret.value;
}

RetGetNthAsNumber UDF_get_nth_as_NumberX(Environment* env, UDFContext *udfc, unsigned n)
{
	struct ret_CLIPSValue_to_Number tmp;
	RetGetNthAsNumber ret;
	UDFValue tmpudf;
	CLIPSValue tmpcv;
	if(!UDFNthArgument(udfc, n, ANY_TYPE_BITS, &tmpudf)){
		ret.err = true;
		ret.value = NUMBER_NAN;
		return ret;
	}
	tmpcv.header = tmpudf.header;
	tmp = CLIPSValue_to_NumberX(env, tmpcv);
	ret.value = tmp.ret;
	ret.err = (tmp.err != 0);
	return ret;
}

RetGetNthAsInt UDF_get_nth_as_int(Environment* env, UDFContext *udfc, unsigned n){
	RetGetNthAsInt ret;
	struct ret_CLIPSValue_to_int retcvtoint;
	UDFValue tmpudf;
	CLIPSValue tmpcv;
	if(!UDFNthArgument(udfc, n, ANY_TYPE_BITS, &tmpudf)){
		ret.err = 1;
		return ret;
	}
	tmpcv.header = tmpudf.header;

	retcvtoint = CLIPSValue_to_int(env, tmpcv);
	if(retcvtoint.err != 0){
		ret.err = 2;
		return ret;
	}
	ret.err = 0;
	ret.value = retcvtoint.ret;
	return ret;
}
