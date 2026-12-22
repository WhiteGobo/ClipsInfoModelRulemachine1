#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include <string.h>

#include "ClipsInfoModelRulemachine1_literals.h"

static int parse_args(int argc, char *argv[]);
static bool test00();

int main(int argc, char *argv[]){
	int err;
	err = parse_args(argc, argv);
	if(err != 0){
		exit(EXIT_FAILURE);
	}
	exit(EXIT_SUCCESS);
}

static bool literal_roundtrip(Environment* env, const char* value){
	int err;
	fprintf(stderr, "\nroundtrip: %s\n", value);
	CLIPSValue tmpcv;
	Literal *lit1, *lit2;
	lit1 = Literal_new(value, NULL);
	err = strcmp(value, Literal_get_utf8_value(lit1));
	if(err != 0){
		fprintf(stderr, "Before Roundtrip failed. got: %s\n", Literal_get_utf8_value(lit1));
		free_Literal(lit1);
		return false;
	}
	tmpcv = Literal_to_CLIPSValue(env, lit1);
	WriteString(env, STDERR, "as Clipsvalue: ");
	WriteCLIPSValue(env, STDERR, &tmpcv);
	WriteString(env, STDERR, "\n");
	lit2 = Literal_from_CLIPSValue(env, tmpcv);
	err = strcmp(
			Literal_get_utf8_value(lit1),
			Literal_get_utf8_value(lit2)
			);
	if(err != 0){
		fprintf(stderr, "Roundtrip failed with \"%s\"\n", value);
	}
	fprintf(stderr, "After Roundtrip:\"%s\"\n", Literal_get_utf8_value(lit2));
	free_Literal(lit1);
	free_Literal(lit2);
	return err == 0;
}

static bool test00(){
	bool ret = true;
	fprintf(stderr, "Testing roundtrip Literal to CLIPSValue to Literal\n");
	Environment* env = CreateEnvironment();
	if(!literal_roundtrip(env, "newline\n")){
		ret = false;
	}
	if(!literal_roundtrip(env, "qq\"\'")){
		ret = false;
	}
	if(!literal_roundtrip(env, "not a newline\\n")){
		ret = false;
	}
	if(!literal_roundtrip(env, "reverse solidus\\")){
		ret = false;
	}
	return ret;
}

static struct option parse_options[] = {
	{"test00", no_argument, NULL, '0'},
        {NULL, 0, NULL, 0}
};

static int parse_args(int argc, char *argv[]){
	int err = 0;
	int c = 0;
	int option_index;
	const char* tmp;
	while(c != -1){
		c = getopt_long(argc, argv, "",
				parse_options, &option_index);
		switch(c){
			case -1: //end of arguments
				break;
			case '0':
				if(!test00()){
					err = 1;
				}
				break;
			default:
				fprintf(stderr, "unrecognized argument\n");
				err = 1;
				break;
		}
	}
	return err;
}

int64_t get_local_timezone(){
	return 0;
}

