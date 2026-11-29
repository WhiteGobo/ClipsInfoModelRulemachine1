#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>

#include <ClipsInfoModelRulemachine1.h>
#include <ClipsInfoModelRulemachine1_list.h>

int main(int argc, char *argv[]){
	int err;
	Environment *env;
	CLIPSValue listcv, retcv, voidcv;
	Multifield *newmf;
	MultifieldBuilder* mfb;

	env = CreateEnvironment();
	err = InfoModelRulemachine1Data_register(env);
	if (err != 0){
		fprintf(stderr, "Failed to register "
				"InfoModelRulemachine1Data\n");
		exit(EXIT_FAILURE);
	}

	mfb = CreateMultifieldBuilder(env, 1);
	MBAppendInteger(mfb, 42);
	listcv.multifieldValue = MBCreate(mfb);
	MBDispose(mfb);
	if(listcv.multifieldValue == NULL){
		fprintf(stderr, "MBCreate failed\n");
		exit(EXIT_FAILURE);
	}

	newmf = CLIPSValue_get_termlist(env, listcv);
	if(newmf == NULL){
		fprintf(stderr, "CLIPSValue_get_termlist failed 1\n");
		exit(EXIT_FAILURE);
	}

	if(newmf->length != 1){
		fprintf(stderr, "CLIPSValue_get_termlist failed 2\n");
		exit(EXIT_FAILURE);
	}
	if(newmf->contents[0].value != listcv.multifieldValue->contents[0].value){
		fprintf(stderr, "CLIPSValue_get_termlist failed 2\n");
		exit(EXIT_FAILURE);
	}
	DestroyEnvironment(env);
	exit(EXIT_SUCCESS);
}
