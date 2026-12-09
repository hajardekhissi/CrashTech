#ifndef AGE_DATA_H
#define AGE_DATA_H

typedef struct Age{
    int age;

    int hommes_conducteurs;
    int hommes_passagers;
    int hommes_pietons;

    int femmes_conductrices;
    int femmes_passageres;
    int femmes_pietonnes;



    struct Age *suivant;

} Age;
Age *creer_maillon(int age);
Age *recherche_age(Age *maillon,int age);
Age *lecture_age(char *nom_fichier);
void pyramide_age(Age *maillon,int sexe,int role);
void menu_age(Age *maillon);
void liberer_liste(Age *maillon);   
void age_data(char *nom_fichier);
#endif

