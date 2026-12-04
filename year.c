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
}
  int lecture(char *nom_fichier , Annee *tab){
  FILE *f = fopen(nom_fichier, "r");
  char ligne[256]; //tableau de caractere pr stocker une ligne du csv

  int year;
  int collision_id;
  int severity;

  int ancien_id =-1; //aucun accident n'a ete lu
  int ancienne_annee = 0; //aucune annee n'a ete lue
  int i; //indice de l'annee dans tab

  if(f==NULL){
    printf("Erreur de l'ouverture du fichier\n");
    return 0;
  }

  while(fgets(ligne,256,f)!=NULL){
    if(sscanf(ligne,"%d;%d;%*[^;];%*d;%*d;%d",&year, &collision_id, &severity)==3){
      i=year-2005; #calcule l'indice de l'annee
      if(i>=0 && i<20){
        if(collision_id!=ancien_id || year!=ancienne_annee){
          tab[i].accidents++;
          ancien_id=collision_id;
          ancienne_annee=year;
        }
        if(severity==1){
          tab[i].nb_indemnes++;
        }
        else if(severity==2){
          tab[i].nb_morts++;
        }
        else if(severity==3){
          tab[i].nb_bgraves++;
        }
        else if(severity==4){
          tab[i].nb_blegers++;
        }
      }

    }
  }
  fclose(f);
  return 1;//la lecture du fichier a marcher 
}

void affichage(Annee *tab,int year){
  int i=year-2005;

  printf("Annee: %d\n",year);
  
  printf("Nombre total d'accidents : %d\n",tab[i].accidents);

  printf("Nombre d'indemnes: %d\n",tab[i].nb_indemnes);

  printf("Nombre de morts: %d\n",tab[i].nb_morts);

  printf("Nombre de blesses graves: %d\n",tab[i].nb_bgraves);

  printf("Nombre de blesses legers: %d\n",tab[i].nb_blegers);

}

void menu(Annee *tab){
  int year;
  printf("Choisir une annee entre 2005 et 2024 :\n");
  printf("Entrer 0 pour quitter\n");
  scanf("%d",&year);

  while(year!=0){

    if (year>=2005 && year<=2024){
      affichage(tab,year);
    }
    else{
      printf("L'annee saisie n'est pas valide\n");
    }
    printf("Choisir une autre annee ou tape 0 pour quitter:\n");
    scanf("%d",&year);
  }
}

  
  
          
        
        
      
      
}
