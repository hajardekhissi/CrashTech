#include <stdio.h>
#include <string.h>
#include "year.h"

void init_tab(Annee *tab){
  for (int i=0;i<20;i++){
      tab[i].accidents=0;
      tab[i].nb_morts=0;
      tab[i].nb_indemnes=0;
      tab[i].nb_bgraves=0;
      tab[i].nb_blegers=0;
  }
int lecture(char *nom_fichier , Annee *tab){
  FILE *f = fopen(nom_fichier, "r");
  char ligne[256];#tableau de caractere pr stocker une ligne du csv
  int year;
  int collision_id;
  int vehicle_id;
  int location;
  int user_type;
  int severity;

  int ancien_id =-1 #cela signifie qu'aucun accident n'a ete lu
}
