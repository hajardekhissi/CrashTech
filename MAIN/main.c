#include <stdio.h>
#include <string.h>
#include "../YEAR_DATA/year_data.h"
#include "../AGE_DATA/age_data.h"
#include "../CRASH_DATA/crash_data.h"

int main(int argc, char *argv[]){

    if(argc!=3){
        printf("Erreur : nombre d'arguments invalide\n");
        return 1;
    }

    if(strcmp(argv[1],"YEAR_DATA")==0){
        year_data(argv[2]);
    }
    else if(strcmp(argv[1],"AGE_DATA")==0){
        age_data(argv[2]);
    }
    else if(strcmp(argv[1],"CRASH_DATA")==0){
        crash_data(argv[2]);
    }
    else{
        printf("Mode invalide\n");
        return 1;
    }

    return 0;
}
