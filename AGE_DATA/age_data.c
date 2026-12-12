#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"

//on cree un maillon pr un age et on met tt les compteurs a zero
Age *creer_maillon(int age){
    Age *nouveau=malloc(sizeof(Age));
    if(nouveau==NULL){
        printf("Erreur d'allocation de la memoire\n");
        return NULL;
    }
    nouveau->age=age;
    nouveau->hommes_conducteurs=0;
    nouveau->hommes_passagers=0;
    nouveau->hommes_pietons=0;
    nouveau->femmes_conductrices=0;
    nouveau->femmes_passageres=0;
    nouveau->femmes_pietonnes=0;
    nouveau->suivant=NULL;
    return nouveau;
}

//on parcours la liste pour boir si un maillon existe pr cet age 
//si on trouve pas on va renvoyer NULL
Age *recherche_age(Age *maillon,int age){
    while(maillon!=NULL){
        if(maillon->age==age){
            return maillon;
        }
        maillon=maillon->suivant;
    }
    return NULL;
}

//on lit le fichier ligne par ligne pr calculer lage des personnes
//on cree maillon si age n'existe pas ds la liste encore 
//et on augmente le compteur correspondants au sexe et au role
Age *lecture_age(char *nom_fichier){
    FILE *f=fopen(nom_fichier,"r");
    char ligne[256];
    int age;
    int annee_de_naissance;
    int sexe;
    int role;
    int annee_accident;
    Age *p_maillon=NULL;

    if(f==NULL){
        printf("Erreur lors de l'ouverture du fichier\n");
        return NULL;
    }

    while(fgets(ligne,256,f)!=NULL){
        if(sscanf(ligne,"%d;%*d;%*[^;];%*d;%d;%*d;%d;%d",&annee_accident,&role,&sexe,&annee_de_naissance)==4){

            age=annee_accident-annee_de_naissance;

            Age *maillon=recherche_age(p_maillon,age);//permet de voir si ya un maillon avec l'age correspondant

            if(maillon==NULL){
                maillon=creer_maillon(age);

                if(maillon==NULL){
                    break;
                }

                maillon->suivant=p_maillon;
                p_maillon=maillon;
            }
            if(sexe==1){
                if(role==1){
                    maillon->hommes_conducteurs++;
            }
                else if(role==2){
                maillon->hommes_passagers++;
        }
                else if(role==3){
                maillon->hommes_pietons++;
           }
            }
            else if(sexe==2){
                if(role==1){
                    maillon->femmes_conductrices++;
                }
                else if(role==2){
                    maillon->femmes_passageres++;
                }
                else if(role==3){
                    maillon->femmes_pietonnes++;
                }
            }
        } 
    } 

    fclose(f);
    return p_maillon;
}
//sa recupere le nbr de prsn pr un age
//selon le sexe et le role choisis
int compteur_age(Age *maillon,int sexe,int role){
    int nb=0;

    // Statistiques des hommes
    if(sexe==1){
        if(role==1){
            nb=maillon->hommes_conducteurs;
        }
        else if(role==2){
            nb=maillon->hommes_passagers;
        }
        else if(role==3){
            nb=maillon->hommes_pietons;
        }
        else{
            nb=maillon->hommes_conducteurs
              +maillon->hommes_passagers
              +maillon->hommes_pietons;
        }
    }

    // Statistiques des femmes
    else if(sexe==2){
        if(role==1){
            nb=maillon->femmes_conductrices;
        }
        else if(role==2){
            nb=maillon->femmes_passageres;
        }
        else if(role==3){
            nb=maillon->femmes_pietonnes;
        }
        else{
            nb=maillon->femmes_conductrices
              +maillon->femmes_passageres
              +maillon->femmes_pietonnes;
        }
    }

    // Statistiques par type d'usager sans filtre de genre
    else{
        if(role==1){
            nb=maillon->hommes_conducteurs
              +maillon->femmes_conductrices;
        }
        else if(role==2){
            nb=maillon->hommes_passagers
              +maillon->femmes_passageres;
        }
        else if(role==3){
            nb=maillon->hommes_pietons
              +maillon->femmes_pietonnes;
        }
    }

    return nb;
}

//on calcul le nbr total de personne et on cherche lage max 
//puis grace a ca on calcule le pourcentage pr chaque age et on affiche les resultat avec d etoile du + grand au +petit age
void pyramide_age(Age *maillon,int sexe,int role){
    Age *p=maillon;
    int total=0;
    int age_max=0;
    float pourcentage;
    while(p!=NULL){
        total+=compteur_age(p,sexe,role);
        if(p->age>age_max){
            age_max=p->age;
        }
        p=p->suivant;
    }

    // Si total est egal a zero, on quitte la fonction
    if(total==0){
        printf("Aucun resultat\n");
        return;
    }

    // On parcourt les ages dans l'ordre decroissant
    for(int age=age_max;age>=0;age--){

        p=recherche_age(maillon,age);

        if(p!=NULL){

            pourcentage=100.0*compteur_age(p,sexe,role)/total;

            int nb_etoiles=pourcentage*10;

            printf("%4d ans | %6.2f %% | ",age,pourcentage);
            for(int i=0;i<30-nb_etoiles/2;i++){
                printf(" ");
            }
            for(int i=0;i<nb_etoiles;i++){
                printf("*");
            }

            printf("\n");
        }
    }
}
//sa permet l'utilisateur de choisir les stat qu'il veut afficher et on appelle la fontction pyramide_age en fonct du choix
    void menu_age(Age *maillon){

        int choix;
        int sexe;
        int role;
        do{
            printf("\n===== AGE_DATA =====\n");
            printf("1. Statistiques par genre\n");
            printf("2. Statistiques par type d'usager\n");
            printf("3. Statistiques avec deux filtres\n");
            printf("4. Quitter\n");
            printf("Votre choix : ");

            if(scanf("%d",&choix)!=1){
                return;
            }

            if(choix==1){

                printf("\n1. Conducteurs\n");
                printf("2. Passagers\n");
                printf("3. Pietons\n");
                printf("4. Tous les usagers\n");
                printf("Votre choix : ");

                if(scanf("%d",&role)!=1){
                    return;
                }

                if(role>=1 && role<=4){

                    printf("\n--- HOMMES ---\n");
                    pyramide_age(maillon,1,role);

                    printf("\n--- FEMMES ---\n");
                    pyramide_age(maillon,2,role);
                }
                else{
                    printf("Choix invalide\n");
                }
            }
            else if(choix==2){

                printf("\n1. Hommes\n");
                printf("2. Femmes\n");
                printf("3. Hommes et femmes\n");
                printf("Votre choix : ");

                if(scanf("%d",&sexe)!=1){
                    return;
                }

                if(sexe>=1 && sexe<=3){

                    printf("\n--- CONDUCTEURS ---\n");
                    pyramide_age(maillon,sexe,1);

                    printf("\n--- PASSAGERS ---\n");
                    pyramide_age(maillon,sexe,2);

                    printf("\n--- PIETONS ---\n");
                    pyramide_age(maillon,sexe,3);
                }
                else{
                    printf("Choix invalide\n");
                }
            }
            else if(choix==3){
                printf("\n1. Hommes\n");
                printf("2. Femmes\n");
                printf("Votre choix : ");

                if(scanf("%d",&sexe)!=1){
                    return;
                }
                printf("\n1. Conducteurs\n");
                printf("2. Passagers\n");
                printf("3. Pietons\n");
                printf("Votre choix : ");

                if(scanf("%d",&role)!=1){
                    return;
                }

                if(sexe>=1 && sexe<=2 && role>=1 && role<=3){

                    // On affiche uniquement la pyramide demandee
                    pyramide_age(maillon,sexe,role);
                }
                else{
                    printf("Choix invalide\n");
                }
            }

            else if(choix!=4){
                printf("Choix invalide\n");
            }
        }while(choix!=4);
}
//sa libere maillon un par un en gardant ladresse du suivant pr pas perdre le reste de la liste
    void liberer_liste(Age *maillon){

    Age *p; // Permet de conserver l'adresse du chainon suivant
    while(maillon!=NULL){
        p=maillon->suivant;
        free(maillon);
        maillon=p;
    }
}
    void age_data(char *nom_fichier){
        Age *maillon=lecture_age(nom_fichier);
        if(maillon==NULL){
            printf("Aucune donnee disponible\n");
            return;
        }
        menu_age(maillon);
        liberer_liste(maillon);
    }

