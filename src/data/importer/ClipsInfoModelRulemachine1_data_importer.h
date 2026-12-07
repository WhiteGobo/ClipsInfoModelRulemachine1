#pragma once

#include <clips.h>

typedef struct s_DataDescription {
	char* data;
	char* format;
} DataDescription;

typedef struct s_Path2Iri {
	char* path;
	char* iri;
} Path2Iri;
typedef struct s_Path2IriArray {
	size_t len;
	Path2Iri* contents;
} Path2IriArray;

int Environment_register_ClipsInfoModelRulemachine1_data_importer(Environment*);
int Environment_add_local_import_location(Environment *env, const char* iri, const char* path);

Path2IriArray* Environment_get_local_import_location(Environment* env);
void free_Path2IriArray(Path2IriArray*);

int Environment_import_from_file(Environment* env, const char* filepath, const char* entailment);
int Environment_import_from_data(Environment* env, const char* data, const char* format, const char* entailment, const char* baseiri);
int Environment_import_from_iri(Environment* env, const char* iri, const char* entailment);
char* Environment_generate_import_iri_from_path(Environment*, const char* path);
DataDescription Environment_get_import_data_from_iri(Environment*, const char* iri);

char* Environment_expand_prefix(Environment* env, const char* prefix, const char* suffix);
int Environment_register_prefix(Environment* env, const char* label, const char* iri);
bool Environment_iterate_over_prefixes(Environment* env, bool (*iter_function)(const char*, const char*, void*), void* user);

bool Environment_is_importable(Environment*, CLIPSValue location);

char* Environment_get_debug_information_for_import(Environment* env);
