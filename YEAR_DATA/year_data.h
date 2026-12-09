#ifndef YEAR_DATA_H
#define YEAR_DATA_H

typedef struct Annee{ 
  int accidents;
  int nb_morts;
  int nb_indemnes;
  int nb_bgraves;
  int nb_blegers;
} Annee;

void init_tab(Annee *tab);
int lecture(char *nom_fichier, Annee *tab);
void affichage(Annee *tab, int year);
void menu(Annee *tab);
void year_data(char *nom_fichier);

#endif
