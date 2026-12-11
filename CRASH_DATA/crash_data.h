#ifndef CRASH_DATA_H
#define CRASH_DATA_H


//Chaine de victime
typedef struct Victime{
    int age;
    int gender;
    int user_type;
    int severity;
    struct Victime *suivant;
} Victime;

//Chaine de vehicule
typedef struct Vehicule{
    int vehicle_id;
    int purpose;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

//AVL noeud
typedef struct Accident{
    char identifiant[13];
    int equilibre;
    Vehicule *vehicules;
    struct Accident *gauche;
    struct Accident *droite;
} Accident;

Vehicule *recherche_vehicule(Vehicule *maillon, int vehicle_id);
Accident *recherche_accident(Accident *a, char *identifiant);
int min(int a, int b);
int max(int a, int b);
Accident *rotationGauche(Accident *a);
Accident *rotationDroite(Accident *a);
Accident *doubleRotationGauche(Accident *a);
Accident *doubleRotationDroite(Accident *a);
Accident *equilibrerAVL(Accident *a);
Accident *insertionAVL(Accident *a, char *identifiant, int *h);
Accident *lecture_crash(char *nom_fichier);
void affichage_crash(Accident *a);
void menu_crash(Accident *racine);
void liberer_victimes(Victime *victime);
void liberer_vehicules(Vehicule *v);
void liberer_avl(Accident *a);
void crash_data(char *nom_fichier);








#endif