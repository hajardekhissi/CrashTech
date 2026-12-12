#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"
//initialise les compteurs  pr chaque annee a zero
void init_tab(Annee *tab){
  for (int i=0;i<20;i++){
      tab[i].accidents=0;
      tab[i].nb_morts=0;
      tab[i].nb_indemnes=0;
      tab[i].nb_bgraves=0;
      tab[i].nb_blegers=0;
  }
}
//lis le fichier pr compter les accidents sans doublons et les victimes selon leur gravite pr chaque annne
  int lecture(char *nom_fichier , Annee *tab){
    FILE *f = fopen(nom_fichier, "r");
    char ligne[256]; //tableau de caractere pr stocker une ligne du csv

    int year;
    int collision_id;
    int severity;


    int i; //indice de l'annee dans tab
    char *identifiants[20]={NULL};
    int max=0;
    if(f==NULL){
      printf("Erreur de l'ouverture du fichier\n");
      return 0;
    }
    // On cherche le plus grand identifiant du fichier
while(fgets(ligne,256,f)!=NULL){
    if(sscanf(ligne,"%d;%d",&year,&collision_id)==2){
        if(collision_id>max){
            max=collision_id;
        }
    }
}

// On cree les tableaux avec toutes les cases a 0
for(int j=0;j<20;j++){
    identifiants[j]=calloc((size_t)max+1,sizeof(char));

    if(identifiants[j]==NULL){
        printf("Erreur d'allocation memoire\n");
        for(int k=0;k<20;k++){
            free(identifiants[k]);
        }
        fclose(f);
        return 0;
    }
}

rewind(f); // On revient au debut du fichier
    printf("Lecture du fichier en cours...\n");
 while(fgets(ligne,256,f)!=NULL){
    if(sscanf(ligne,"%d;%d;%*[^;];%*d;%*d;%d",
              &year,&collision_id,&severity)==3){

        i=year-2005;

        if(i>=0 && i<20){

            // On verifie si l'accident a deja ete compte
            if(collision_id>=0 && collision_id<=max){
                if(identifiants[i][collision_id]==0){
                    identifiants[i][collision_id]=1;
                    tab[i].accidents++;
                }
            }

            // On compte les victimes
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

printf("Lecture terminee !\n");

    for(int j=0; j<20; j++){
    free(identifiants[j]);
    }
    // On libere la memoire des tableaux d'identifiants
// car on n'en a plus besoin apres la lecture du fichier
    fclose(f);
    return 1;

  }
//affichage d stat de l'annee choisi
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
void year_data(char *nom_fichier){
  Annee tab[20];//sa cree le tableau

  init_tab(tab);//initialise le tableau

  if(lecture(nom_fichier, tab)==1){
    menu(tab);
  }
  else{
    printf("Erreur de lecture du fichier\n");
  }

}

  
  
          
        
        
      
      

