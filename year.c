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
  char ligne[256]; #tableau de caractere pr stocker une ligne du csv

  int year;
  int collision_id;
  int severity;

  int ancien_id =-1; #aucun accident n'a ete lu
  int ancienne_annee = 0; #aucune annee n'a ete lue
  int i; #indice de l'annee dans tab

  if(f==NULL){
    printf("Erreur de l'ouverture du fichier\n");
    return 0;
  }

  while(fgets(ligne,256,f)!=NULL){
    if(sscanf(ligne,"%d;%d;%d",&year, &collision_id, &severity)==3){
      i=year-2005; #calcule l'indice de l'annee
      if(i>=0 && i<20){
        if(collision_id!=ancien_id || year!=ancienne_annee){
          tab[i].accidents++;
          ancien_id=collision_id;
          ancienne_annee=year;
        }
        
        
      
      
}
