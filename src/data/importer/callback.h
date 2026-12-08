#pragma once

typedef struct s_CallbackConfig CallbackConfig;

typedef struct s_DataDescription {
	char* data;
	char* format;
} DataDescription;



CallbackConfig* CallbackConfig_new();
void free_CallbackConfig(CallbackConfig*);

int CallbackConfig_add_local_location(CallbackConfig*, const char* iri, const char* path);
char* CallbackConfig_path2iri(CallbackConfig*, const char* path);
//char* CallbackConfig_iri2path(CallbackConfig*, const char* iri);

/**
 * Guard for CallbackConfig_get_data
 */
bool CallbackConfig_is_importable(CallbackConfig*, const char* iri);

DataDescription CallbackConfig_get_data(CallbackConfig*, const char* iri);
void release_DataDescription(DataDescription);

Path2IriArray* CallbackConfig_get_all_path2iri(CallbackConfig*);

void fprintf_CallbackConfig(FILE*, CallbackConfig*);
