#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>

#include <ClipsInfoModelRulemachine1.h>
#include <ClipsInfoModelRulemachine1_list.h>

int main(int argc, char *argv[]){
	int err;
	Environment *env;
	CLIPSValue retcv, voidcv;

	env = CreateEnvironment();
	err = InfoModelRulemachine1Data_register(env);
	if (err != 0){
		fprintf(stderr, "Failed to register "
				"InfoModelRulemachine1Data\n");
		exit(EXIT_FAILURE);
	}

	voidcv.voidValue = VoidConstant(env);
	retcv = CLIPSValue_new_termlist(env, NULL, voidcv);
	if(voidcv.value == retcv.value){
		fprintf(stderr, "ERROR CLIPSValue_new_termlist returned void\n");
		exit(EXIT_FAILURE);
	}
	DestroyEnvironment(env);
	exit(EXIT_SUCCESS);
}
