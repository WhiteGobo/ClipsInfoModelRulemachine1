#include "udfdescription.h"
#include "extractor.h"
#include "helper.h"

#include "namespace_CIMR1.h"
#include "ClipsInfoModelRulemachine1_data_importer.h"


const UDFDescription builtinFunctionList_ImportExport[];

static void rif_import(Environment *env, UDFContext *udfc, UDFValue *out);
static void can_be_imported(Environment *env, UDFContext *udfc, UDFValue *out);
static void rif_import_errorprint(Environment* env, int err, const char* location, const char* entailment);
static void rif_load(Environment *env, UDFContext *udfc, UDFValue *out);
static void rif_export(Environment *env, UDFContext *udfc, UDFValue *out);
static void rdf_export(Environment *env, UDFContext *udfc, UDFValue *out);
static void register_prefix(Environment *env, UDFContext *udfc, UDFValue *out);

const UDFDescription builtinFunctionList_ImportExport[] = {
	{"<"_CIMR1_import_">", "*", 1, 2, "*",
		rif_import, "rif_import"},
	{"<"_CIMR1_can_be_imported_">", "b", 1, 1, "*",
		can_be_imported, "can_be_imported"},
	{"<"_CIMR1_load_">", "*", 2, 3, "*",
		rif_load, "rif_load"},
	{"<"_CIMR1_export_rif_">", "*", 0, 1, "*",
		rif_export, "rif_export"},
	{"<"_CIMR1_export_rdf_">", "*", 0, 1, "*",
		rdf_export, "rdf_export"},
	{"<"_CIMR1_register_prefix_">", "*", 2, 2, "*",
		register_prefix, "register_prefix"},
	{NULL, NULL, 0,0, NULL, NULL, NULL},
};

static void rif_load(Environment *env, UDFContext *udfc, UDFValue *out){
	int err;
	Literal *data_lit, *format_lit, *entailment_lit;
	const char *data_value, *format_value, *entailment_value;

	data_lit = UDF_get_nth_as_literal(env, udfc, 1);
	data_value = Literal_get_utf8_value(data_lit);
	if(data_value == NULL){
		fprintf(stderr, "ERROR rif-load failed(data value)\n");
		UDFThrowError(udfc);
		return;
	}
	format_lit = UDF_get_nth_as_literal(env, udfc, 2);
	format_value = Literal_get_utf8_value(format_lit);
	if(format_value == NULL){
		fprintf(stderr, "ERROR rif-load failed(format value)\n");
		UDFThrowError(udfc);
		return;
	}
	if(3 <= UDFArgumentCount(udfc)){
		entailment_lit = UDF_get_nth_as_literal(env, udfc, 3);
		entailment_value = Literal_get_value(entailment_lit);
		if(entailment_value == NULL){
			fprintf(stderr, "ERROR rif-load failed"
					"(entailment value)\n");
			UDFThrowError(udfc);
			return;
		}
	} else {
		entailment_lit = NULL;
		entailment_value = NULL;
	}
	err = Environment_import_from_data(env, data_value, format_value, entailment_value, NULL);
	if (err != 0){
		fprintf(stderr, "Failed CIMR1_load_data_from_rdf\n");
		UDFThrowError(udfc);
	}
	free_Literal(data_lit);
	free_Literal(format_lit);
	free_Literal(entailment_lit);
}

static void rif_export(Environment *env, UDFContext *udfc, UDFValue *out){
	char* tmpout;
	Literal *format = NULL;
	Literal *retlit;
	CLIPSValue ret;
	const char *format_value = "ttl";
	if(1 <= UDFArgumentCount(udfc)){
		format = UDF_get_nth_as_literal(env, udfc, 1);
		format_value = Literal_get_value(format);
	}
	tmpout = Environment_export_rif_data(env, format_value);
	free_Literal(format);
	if(tmpout == NULL){
		fprintf(stderr, "CIMR1:rif-export failed\n");
		return;
	}
	retlit = Literal_new(tmpout, NULL);
	ret = Literal_to_CLIPSValue(env, retlit);
	out->value = ret.value;
	free(tmpout);
	free_Literal(retlit);
}


static void rdf_export(Environment *env, UDFContext *udfc, UDFValue *out){
	char* tmpout;
	Literal *format = NULL;
	Literal *retlit;
	CLIPSValue ret;
	const char *format_value = "ttl";
	if(1 <= UDFArgumentCount(udfc)){
		format = UDF_get_nth_as_literal(env, udfc, 1);
		format_value = Literal_get_value(format);
	}
	tmpout = Environment_export_rdf_data(env, format_value);
	free_Literal(format);
	if(tmpout == NULL){
		fprintf(stderr, "CIMR1:rdf-export failed\n");
		return;
	}
	retlit = Literal_new(tmpout, NULL);
	ret = Literal_to_CLIPSValue(env, retlit);
	out->value = ret.value;
	free(tmpout);
	free_Literal(retlit);
}

static void can_be_imported(Environment *env, UDFContext *udfc, UDFValue *out){
	bool ret;
	int err;
	CLIPSValue location_cv;
	UDFValue tmpudf;
	if(!UDFNthArgument(udfc, 1, ANY_TYPE_BITS, &tmpudf)){
		fprintf(stderr, "Failed to get first argument\n");
		out->lexemeValue = CreateBoolean(env, false);
		//UDFThrowError
		return;
	}
	location_cv.value = tmpudf.value;

	ret = Environment_is_importable(env, location_cv);
	out->lexemeValue = CreateBoolean(env, ret);
}

static void rif_import(Environment *env, UDFContext *udfc, UDFValue *out){
	int err;
	Literal *location, *entailment;
	const char *location_value, *entailment_value;

	location = UDF_get_nth_as_literal(env, udfc, 1);
	location_value = Literal_get_value(location);
	if(location_value == NULL){
		fprintf(stderr, "ERROR import failed(location value)\n");
		UDFThrowError(udfc);
		return;
	}
	if(2 <= UDFArgumentCount(udfc)){
		entailment = UDF_get_nth_as_literal(env, udfc, 2);
		entailment_value = Literal_get_value(entailment);
		if(entailment_value == NULL){
			fprintf(stderr, "ERROR import failed(entailment value)\n");
			UDFThrowError(udfc);
			return;
		}
	} else {
		entailment = NULL;
		entailment_value = NULL;
	}
	err = Environment_import_from_iri(env,
			location_value,
			entailment_value);
	if(err == 0){
		out->lexemeValue = TrueSymbol(env);
	} else {
		rif_import_errorprint(env, err, location_value, entailment_value);
		out->lexemeValue = FalseSymbol(env);
	}
	free_Literal(entailment);
	free_Literal(location);
}

static void rif_import_errorprint(Environment* env, int err, const char* location, const char* entailment)
{
	char *tmp;
	WriteString(env, STDERR, "ERROR rif_import of ");
	WriteString(env, STDERR, location);
	if (entailment != NULL){
		WriteString(env, STDERR, " with entailment ");
		WriteString(env, STDERR, entailment);
	}
	WriteString(env, STDERR, " failed.\n");
	tmp = Environment_get_debug_information_for_import(env);
	if(tmp != NULL){
		WriteString(env, STDERR, tmp);
	}
	WriteString(env, STDERR, "\n");
	free(tmp);
}

static void register_prefix(Environment *env, UDFContext *udfc, UDFValue *out){
	int err;
	Literal *label_lit, *iri_lit;
	const char *label, *iri;
	label_lit = UDF_get_nth_as_literal(env, udfc, 1);
	label = Literal_get_value(label_lit);
	iri_lit = UDF_get_nth_as_literal(env, udfc, 2);
	iri = Literal_get_value(iri_lit);
	if(label == NULL || iri == NULL){
		fprintf(stderr, "ERROR register-prefix\n");
		return;
	}
	err = Environment_register_prefix(env, label, iri);
}
