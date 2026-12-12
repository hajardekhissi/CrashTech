#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crash_data.h"

// Cree un chainon de victime avec les informations fournies et retourne un pointeur vers ce chainon. Si l'allocation de memoire echoue, retourne NULL.
Victime *creer_victime(int age, int gender, int user_type, int severity){
    Victime *nouveau = malloc(sizeof(Victime));

    if(nouveau == NULL){
        printf("Erreur d'allocation de la memoire\n");
        return NULL;
    }
    nouveau->age = age;
    nouveau->gender = gender;
    nouveau->user_type = user_type;
    nouveau->severity = severity;
    nouveau->suivant = NULL;

    return nouveau;
}

// Cree un chainon de vehicule avec les informations fournies et retourne un pointeur vers ce chainon. Si l'allocation de memoire echoue, retourne NULL.
Vehicule *creer_vehicule(int vehicle_id, int purpose){
    Vehicule *nouveau = malloc(sizeof(Vehicule));

    if(nouveau == NULL){
        printf("Erreur d'allocation de la memoire\n");
        return NULL;
    }

    nouveau->vehicle_id = vehicle_id;
    nouveau->purpose = purpose;
    nouveau->victimes = NULL;
    nouveau->suivant = NULL;

    return nouveau;
}
//creation d'un noeud pr un accident 
Accident *creer_accident(char *identifiant){
    Accident *nouveau = malloc(sizeof(Accident));

    if(nouveau == NULL){
        printf("Erreur d'allocation de la memoire\n");
        return NULL;
    }

    strcpy(nouveau->identifiant, identifiant);
    nouveau->equilibre = 0;
    nouveau->vehicules = NULL;
    nouveau->gauche = NULL;
    nouveau->droite = NULL;

    return nouveau;
}
//cherche un vehicule dans la liste chainee
Vehicule *recherche_vehicule(Vehicule *maillon, int vehicle_id){
    while(maillon != NULL){
        if(maillon->vehicle_id == vehicle_id){
            return maillon;
        }
        maillon = maillon->suivant;
    }
    return NULL;
}
//cherche un accident ds l'avl grace a son id
Accident *recherche_accident(Accident *a, char *identifiant){
    if(a == NULL){
        return NULL;
    }
    else if(strcmp(identifiant, a->identifiant) == 0){
        return a;
    }
    else if(strcmp(identifiant, a->identifiant) < 0){
        return recherche_accident(a->gauche, identifiant);
    }
    else{
        return recherche_accident(a->droite, identifiant);
    }
}

// Retourne le minimum des deux entiers
int min(int a, int b){
    if(a < b){
        return a;
    }
    else{
        return b;
    }
}

// Retourne le maximum des deux entiers
int max(int a, int b){
    if(a > b){
        return a;
    }
    else{
        return b;
    }
}

Accident *rotationGauche(Accident *a){
    Accident *pivot;
    int eq_a;
    int eq_p;

    pivot = a->droite;
    a->droite = pivot->gauche;
    pivot->gauche = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - max(eq_p, 0) - 1;
    pivot->equilibre = min(min(eq_a-2, eq_a+eq_p-2), eq_p-1);

    a = pivot;
    return a;
}
Accident *rotationDroite(Accident *a){
    Accident *pivot;
    int eq_a;
    int eq_p;
    
    pivot = a->gauche;
    a->gauche = pivot->droite;
    pivot->droite = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - min(eq_p, 0) + 1;
    pivot->equilibre = max(max(eq_a+2, eq_a+eq_p+2), eq_p+1);

    a = pivot;
    return a;
}

Accident *doubleRotationGauche(Accident *a){
    a->droite = rotationDroite(a->droite);
    return rotationGauche(a);
}

Accident *doubleRotationDroite(Accident *a){
    a->gauche = rotationGauche(a->gauche);
    return rotationDroite(a);
}
//sa choisi la rotation selon le desequilibre du noeud
Accident *equilibrerAVL(Accident *a){
    if(a->equilibre >= 2){
        if(a->droite->equilibre >= 0){
            return rotationGauche(a);
        }
        else{
            return doubleRotationGauche(a);
        }
    }

    else if(a->equilibre <= -2){
        if(a->gauche->equilibre <= 0){
            return rotationDroite(a);
        }
        else{
            return doubleRotationDroite(a);
        }
    }

    return a;
}
//sa insere un accident ds lavl tt en gardant lavl equilibre
Accident *insertionAVL(Accident *a, char *identifiant, int *h){
    if(a == NULL){
        *h = 1;
        return creer_accident(identifiant);
    }
    else if(strcmp(identifiant, a->identifiant) < 0){
        a->gauche = insertionAVL(a->gauche, identifiant, h);
        *h = -*h;
    }
    else if(strcmp(identifiant, a->identifiant) > 0){
        a->droite = insertionAVL(a->droite, identifiant, h);
    }
    else{
        *h = 0;
        return a;
    }
    if(*h != 0){
        a->equilibre = a->equilibre + *h;
        a = equilibrerAVL(a);

        if(a->equilibre == 0){
            *h = 0;
        }
        else{
            *h = 1;
        }
    }

    return a;
}

//sa lit le fichier et construit l'avl avec les vehicule et victime
Accident *lecture_crash(char *nom_fichier){
    FILE *f=fopen(nom_fichier,"r");
    char ligne[256];
    char identifiant[13];
    int year;
    int collision_id;
    int vehicle_id;
    int user_type;
    int severity;
    int gender;
    int birth_year;
    int purpose;
    int age;
    int h;
    Accident *racine=NULL;

    if(f==NULL){
        printf("Erreur lors de l'ouverture du fichier\n");
        return NULL;
    }

    while(fgets(ligne,256,f)!=NULL){
        if(sscanf(ligne,"%d;%d;%d;%*d;%d;%d;%d;%d;%d",&year,&collision_id,&vehicle_id,&user_type,&severity,&gender,&birth_year,&purpose)==8){

            age=year-birth_year;


            snprintf(identifiant,13,"%04d%08d",year,collision_id);

            racine=insertionAVL(racine,identifiant,&h);
            Accident *a=recherche_accident(racine,identifiant);

            if(a==NULL){
                break;
            }
            Vehicule *v=recherche_vehicule(a->vehicules,vehicle_id);

            if(v==NULL){
                v=creer_vehicule(vehicle_id,purpose);

                if(v==NULL){
                    break;
                }

                v->suivant=a->vehicules;
                a->vehicules=v;
            }

            Victime *victime=creer_victime(age,gender,user_type,severity);

            if(victime==NULL){
                break;
            }

            victime->suivant=v->victimes;
            v->victimes=victime;
        }
    }

    fclose(f);
    return racine;
}
//affiche tt les infos d vehicules et victimes de l'accident
void affichage_crash(Accident *a){

    if(a==NULL){
        printf("Accident introuvable\n");
        return;
    }

    printf("\n===== ACCIDENT %s =====\n",a->identifiant);

    Vehicule *v=a->vehicules;

    // Parcours de la liste des vehicules
    while(v!=NULL){

        printf("\nVehicule : %d\n",v->vehicle_id);


        printf("Type de trajet : ");

        if(v->purpose==1){
            printf("Domicile - travail\n");
        }
        else if(v->purpose==2){
            printf("Domicile - ecole\n");
        }
        else if(v->purpose==3){
            printf("Courses\n");
        }
        else if(v->purpose==4){
            printf("Deplacement professionnel\n");
        }
        else if(v->purpose==5){
            printf("Loisirs\n");
        }
        else if(v->purpose>=6){
            printf("Autres\n");
        }
        else{
            printf("Non renseigne\n");
        }

        Victime *victime=v->victimes;


        while(victime!=NULL){


            printf("\nAge : %d ans\n",victime->age);


            printf("Genre : ");

            if(victime->gender==1){
                printf("Masculin\n");
            }
            else if(victime->gender==2){
                printf("Feminin\n");
            }
            else{
                printf("Non releve\n");
            }


            printf("Type d'usager : ");

            if(victime->user_type==1){
                printf("Conducteur\n");
            }
            else if(victime->user_type==2){
                printf("Passager\n");
            }
            else if(victime->user_type==3){
                printf("Pieton\n");
            }
            else{
                printf("Inconnu\n");
            }

           
            printf("Gravite : ");

            if(victime->severity==1){
                printf("Indemne\n");
            }
            else if(victime->severity==2){
                printf("Tue\n");
            }
            else if(victime->severity==3){
                printf("Blesse grave\n");
            }
            else if(victime->severity==4){
                printf("Blesse leger\n");
            }
            else{
                printf("Inconnue\n");
            }

            victime=victime->suivant;
        }

        v=v->suivant;
    }
}
void menu_crash(Accident *racine){
    int year;
    int collision_id;
    char identifiant[13];

    printf("Entrez l'annee de l'accident : ");
    if(scanf("%d",&year)!=1){
        return;
    }

    printf("Entrez l'ID de l'accident : ");
    if(scanf("%d",&collision_id)!=1){
        return;
    }

    if(year>=2005 && year<=2024 && collision_id>=0 && collision_id<=99999999){


        snprintf(identifiant,13,"%04d%08d",year,collision_id);

        Accident *a=recherche_accident(racine,identifiant);

        affichage_crash(a);
    }
    else{
        printf("Annee ou identifiant invalide\n");
    }
}
//libere la liste des victimes
void liberer_victimes(Victime *victime){
    Victime *p;

    while(victime!=NULL){
        p=victime->suivant;
        free(victime);
        victime=p;
    }
}
//libere la liste des vehicule et de leur victimes
void liberer_vehicules(Vehicule *v){
    Vehicule *p;

    while(v!=NULL){
        liberer_victimes(v->victimes);
        p=v->suivant;
        free(v);
        v=p;
    }
}
//libere les noeud de l'avl et leur listes
void liberer_avl(Accident *a){
    if(a==NULL){
        return;
    }

    liberer_avl(a->gauche);
    liberer_avl(a->droite);
    liberer_vehicules(a->vehicules);
    free(a);
}

void crash_data(char *nom_fichier){
    Accident *racine=lecture_crash(nom_fichier);

    if(racine==NULL){
        printf("Aucune donnee disponible\n");
        return;
    }

    menu_crash(racine);
    liberer_avl(racine);
}
