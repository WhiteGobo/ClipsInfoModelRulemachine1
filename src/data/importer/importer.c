#include "ClipsInfoModelRulemachine1_data_importer.h"
#include "callback.h"
#include "ClipsInfoModelRulemachine1_literals.h"

#include <Mime2Rdf4C.h>
#include <DataloaderRDF.h>
#include <RIFImporterDebug.h>

#include <CIriHelper.h>

#ifndef INFO_MODEL_RULEMACHINE1_DATA_IMPORTER_INDEX
#define INFO_MODEL_RULEMACHINE1_DATA_IMPORTER_INDEX USER_ENVIRONMENT_DATA + 17
#endif

typedef struct s_MyData {
	CallbackConfig* cfg;
	PrefixMap* prefixmap;
} MyData;

extern int load_RIFIData_into_Environment(RIFIData* data, Environment *env);

static CallbackConfig* Environment_get_importer_CallbackConfig(Environment* env);
static void release_data(Environment*);
static void take_prefixes(Environment*, Mime2Rdf4C_ParserConfig*);

int Environment_register_ClipsInfoModelRulemachine1_data_importer(Environment* env)
{
	bool success;
	success = AllocateEnvironmentData(env, INFO_MODEL_RULEMACHINE1_DATA_IMPORTER_INDEX,
					sizeof(MyData),
					release_data);
	if(!success){
		return 1;
	}
	MyData* data = (MyData*) GetEnvironmentData(env,
				INFO_MODEL_RULEMACHINE1_DATA_IMPORTER_INDEX);
	data->cfg = CallbackConfig_new();
	data->prefixmap = PrefixMap_new();
	if(data->cfg == NULL || data->prefixmap == NULL){
		free_PrefixMap(data->prefixmap);
		free_CallbackConfig(data->cfg);
		return 1;
	}
	return 0;
}

static void release_data(Environment* env){
	if(env == NULL) return;
	MyData* data = (MyData*) GetEnvironmentData(env,
				INFO_MODEL_RULEMACHINE1_DATA_IMPORTER_INDEX);
	free_CallbackConfig(data->cfg);
	free_PrefixMap(data->prefixmap);
	data->cfg = NULL;
}

int Environment_add_local_import_location(Environment *env, const char* iri, const char* path){
	int err;
	CallbackConfig* config = Environment_get_importer_CallbackConfig(env);
	err = CallbackConfig_add_local_location(config, iri, path);
	return err;
}

bool Environment_is_importable(Environment* env, CLIPSValue location_cv){
	bool ret;
	Literal* location_lit;
	const char* val_location;
	location_lit = Literal_from_CLIPSValue(env, location_cv);
	val_location = Literal_get_value(location_lit);
	if(val_location == NULL){
		free_Literal(location_lit);
		return false;
	}
	CallbackConfig* config = Environment_get_importer_CallbackConfig(env);
	fprintf(stderr, "WARNING Environment_is_importable is not fully implemetned\n");
	switch(Literal_get_type(location_lit)){
		case URI:
		case TYPEDLITERAL:
		case LANGLITERAL:
			ret = true;
			break;
		case BNODE:
		default:
			ret = false;
	}
	free_Literal(location_lit);
	return ret;
}

int Environment_import_from_iri(Environment* env, const char* iri, const char* entailment){
	int err;
	CallbackConfig* config = Environment_get_importer_CallbackConfig(env);
	//return err;

	DRDFDataloader* dataloader = DRDFDataloader_new();
	if (dataloader == NULL){
		fprintf(stderr, "ERROR Environment_import_from_iri\n");
		return 1;
	}

	Path2IriArray* qq = CallbackConfig_get_all_path2iri(config);

	for (size_t i = 0; i<qq->len; i++){
		Path2Iri x = qq->contents[i];
		switch(DRDFDataloader_add_path_iri(dataloader, x.path, x.iri)){
			case 0:
				break;
			default:
				free_Path2IriArray(qq);
				free_DRDFDataloader(dataloader);
				fprintf(stderr, "Internal ERROR Environment_import_from_iri\n");
				return 1;
		}
	}
	free_Path2IriArray(qq);
	RIFIGraph* graph = RIFIGraph_new();
	if (graph == NULL){
		free_DRDFDataloader(dataloader);
		fprintf(stderr, "Internal ERROR Environment_import_from_iri\n");
		return 1;
	}
	err = DRDFDataloader_load_data(dataloader, iri,
					(TripleHandler*) RIFIGraph_add, graph);
	free_DRDFDataloader(dataloader);
	if(err != 0){
		fprintf(stderr, "ERROR Environment_import_from_iri\n");
		return 1;
	}
	RIFIData* data = RIFIGraph_to_RIFIData(graph, entailment);
	if (data == NULL){
		fprintf(stderr, "Internal Error.RIFIGraph_to_RIFIData failed\n");
		return 1;
	}
	err = load_RIFIData_into_Environment(data, env);
	if(err != 0){
		fprintf(stderr, "Something went wrong during "
				"load_RIFIData_into_environment\n");
	}
	return err;
}

static void set_prefixes(Environment* env, Mime2Rdf4C_ParserConfig* parser);
int Environment_import_from_data(Environment* env, const char* data, const char* format, const char* entailment)
{
	int64_t err;
	Mime2Rdf4C_ParserConfig* parser;

	parser = Mime2Rdf4C_get_parser_from_ext(format);
	if(parser == NULL){
		parser = Mime2Rdf4C_get_parser_from_mediatype(format);
	}
	if(parser == NULL){
		fprintf(stderr, "ERROR Environment_import_from_data(format)\n");
		return 1;
	}

	set_prefixes(env, parser);

	RIFIGraph* graph = RIFIGraph_new();
	if (graph == NULL){
		free_Mime2Rdf4CParserConfig(parser);
		fprintf(stderr, "INTERNAL ERROR Environment_import_from_data\n");
		return 1;
	}
	err = Mime2Rdf4C_parse(data, (TripleHandler*) RIFIGraph_add, graph, parser);
	take_prefixes(env, parser);
	free_Mime2Rdf4CParserConfig(parser);
	RIFIData* rifidata = RIFIGraph_to_RIFIData(graph, entailment);
	if (rifidata == NULL){
		fprintf(stderr, "INTERNAL ERROR Environment_import_from_data\n");
		return 1;
	}
	err = load_RIFIData_into_Environment(rifidata, env);
	if(err != 0){
		fprintf(stderr, "ERROR Environment_import_from_data\n");
	}
	return err;
}


static bool iter_set_prefix(const char* label, const char* iri, void* user);
static void set_prefixes(Environment* env, Mime2Rdf4C_ParserConfig* parser){
	Environment_iterate_over_prefixes(env, iter_set_prefix, parser);
}
static bool iter_set_prefix(const char* label, const char* iri, void* user){
	int err;
	err = Mime2Rdf4C_set_prefix((Mime2Rdf4C_ParserConfig*) user, label, iri);
	return true;
}


static bool iter_take_unknown_prefix(const char* label, const char* iri, void* user);
static void take_prefixes(Environment* env, Mime2Rdf4C_ParserConfig* parser){
	Mime2Rdf4C_iterate_over_prefixes(parser, iter_take_unknown_prefix, env);
}

static bool iter_take_unknown_prefix(const char* label, const char* iri, void* user)
{
	char* tmp = NULL;
	Environment *env = (Environment*) user;
	tmp = Environment_expand_prefix(env, label, "");
	if(tmp == NULL){
		Environment_register_prefix(env, label, iri);
	}
	free(tmp);
	return true;
}



static CallbackConfig* Environment_get_importer_CallbackConfig(Environment* env){
	MyData* data = (MyData*) GetEnvironmentData(env,
				INFO_MODEL_RULEMACHINE1_DATA_IMPORTER_INDEX);
	return data->cfg;
}


char* Environment_generate_import_iri_from_path(Environment* env, const char* path)
{
	CallbackConfig* config = Environment_get_importer_CallbackConfig(env);
	return CallbackConfig_path2iri(config, path);
}

DataDescription Environment_get_import_data_from_iri(Environment* env, const char* iri)
{
	CallbackConfig* config = Environment_get_importer_CallbackConfig(env);
	return CallbackConfig_get_data(config, iri);
}

char* Environment_get_debug_information_for_import(Environment* env){
	char* ret;
	CallbackConfig* config = Environment_get_importer_CallbackConfig(env);
	if(config == NULL){
		ret = malloc(sizeof("BrokenImport()") + 1);
		sprintf(ret, "BrokenImport()");
		return ret;
	}
	Path2IriArray* qq = CallbackConfig_get_all_path2iri(config);
	size_t l = sizeof("ImportIri2Path()")+5;
	for (size_t i = 0; i<qq->len; i++){
		Path2Iri x = qq->contents[i];
		l += sizeof("->, ") + strlen(x.path) + strlen(x.iri);
	}
	ret = malloc(l+1);
	char* tmp = ret;
	sprintf(tmp, "ImportIri2Path(");
	tmp += strlen(tmp);
	for (size_t i = 0; i<qq->len; i++){
		Path2Iri x = qq->contents[i];
		sprintf(tmp, "%s->%s, ", x.iri, x.path);
		tmp += strlen(tmp);
	}
	sprintf(tmp, ")");
	return ret;
}

Path2IriArray* Environment_get_local_import_location(Environment* env){
	CallbackConfig* cfg = Environment_get_importer_CallbackConfig(env);
	return CallbackConfig_get_all_path2iri(cfg);
}


int Environment_register_prefix(Environment* env, const char* label, const char* iri){
	MyData* data = (MyData*) GetEnvironmentData(env,
				INFO_MODEL_RULEMACHINE1_DATA_IMPORTER_INDEX);
	return PrefixMap_set_prefix_a(data->prefixmap, label, iri);
}

bool Environment_iterate_over_prefixes(Environment* env, bool (*iter_function)(const char*, const char*, void*), void* user)
{
	bool ret;
	MyData* data = (MyData*) GetEnvironmentData(env,
				INFO_MODEL_RULEMACHINE1_DATA_IMPORTER_INDEX);
	ret = PrefixMap_iterate(data->prefixmap, iter_function, user);
	return ret;
}

char* Environment_expand_prefix(Environment* env, const char* prefix, const char* suffix)
{
	MyData* data = (MyData*) GetEnvironmentData(env,
				INFO_MODEL_RULEMACHINE1_DATA_IMPORTER_INDEX);
	return PrefixMap_expand_a(data->prefixmap, prefix, suffix);
}
