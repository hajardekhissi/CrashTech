# 🚗 CrashTech 🚗

## À propos du Projet

CrashTech est un projet réalisé en langage C qui permet d'étudier les accidents de la route en France entre 2005 et 2024.
Notre programme permet de consulter les statistiques des accidents par année, d'afficher des pyramides d'âges et de rechercher un accident à partir de son identifiant et de son année.

Les données des accidents sont récupérées à partir de fichiers CSV.

### Construit avec

![GCC](https://img.shields.io/badge/-GCC-05122A?style=for-the-badge&logo=gnu)
![C](https://img.shields.io/badge/-C-05122A?style=for-the-badge&logo=c)
![Make](https://img.shields.io/badge/-Make-05122A?style=for-the-badge)
![Linux](https://img.shields.io/badge/-Linux-05122A?style=for-the-badge&logo=linux)

## Installation et Utilisation

### Pré-requis

- Un compilateur C (GCC).
- L'outil `make` pour la compilation.

**Bibliothèques utilisées :** `stdio.h`, `stdlib.h` et `string.h`.

### Guide d'installation et Compilation

Placez-vous dans le dossier du projet depuis votre terminal.

1. **Nettoyer le projet :**

   ```bash
   make clean
   ```

   Cette commande permet de supprimer les fichiers générés par le Makefile lors des anciennes compilations.

2. **Compiler le programme :**

   ```bash
   make
   ```

   Cette commande permet de compiler le programme et de créer l'exécutable `crashTech`.

### Fonctionnalités

Notre programme est composé de trois parties :

1. **YEAR_DATA** : Cette partie permet de connaître le nombre d'accidents, de morts, d'indemnes, de blessés graves et de blessés légers pour une année donnée. Nous avons utilisé des tableaux pour stocker les statistiques.

2. **AGE_DATA** : Cette partie permet d'afficher des pyramides d'âges en pourcentages. L'utilisateur peut choisir d'afficher les statistiques par genre, par type d'usager ou selon les deux critères. Nous avons utilisé une liste chaînée pour stocker les données.

3. **CRASH_DATA** : Cette partie permet de rechercher un accident et d'afficher les véhicules impliqués, le motif du déplacement ainsi que les informations des victimes. Nous avons utilisé un AVL et des listes chaînées.

### Guide d'utilisation

Pour lancer le programme, il faut préciser le mode de traitement souhaité ainsi que le fichier CSV à utiliser.

1. **YEAR_DATA**

   ```bash
   ./crashTech YEAR_DATA Fichier/cy_crash_tech_big_shuffled.csv
   ```

   Entrez l'année souhaitée entre 2005 et 2024. Vous pouvez consulter plusieurs années ou taper `0` pour quitter.

2. **AGE_DATA**

   ```bash
   ./crashTech AGE_DATA Fichier/cy_crash_tech_big_shuffled.csv
   ```

   Choisissez le type de statistiques souhaité dans le menu et suivez les instructions affichées. Tapez `4` dans le menu principal pour quitter.

3. **CRASH_DATA**

   ```bash
   ./crashTech CRASH_DATA Fichier/cy_crash_tech_big_shuffled.csv
   ```
Entrez l'année et l'identifiant de l'accident recherché.
Par exemple, vous pouvez entrer l'année `2006` et l'identifiant `1982`.
Si l'accident est trouvé, ses informations seront affichées. Sinon, le programme indiquera que l'accident est introuvable.
Sous Windows, dans un terminal Bash, utilisez `./crashTech.exe` à la place de `./crashTech`.

## Fichiers

Les données des accidents sont stockées dans des fichiers CSV présents dans le dossier `Fichier`.
Chaque ligne représente un usager impliqué dans un accident. Les différentes informations sont séparées par des points-virgules (`;`).
Le format de chaque ligne est le suivant :

`year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose`
Par exemple : `2015;00042664;2;2;2;1;2;2014;0`

## Tests

Nous avons testé notre programme avec les trois fichiers CSV fournis :

- `cy_crash_tech_big_shuffled.csv`
- `cy_crash_tech_big_sorted.csv`
- `cy_crash_tech_small_sorted (1).csv`

Nous avons ainsi pu tester notre programme avec des fichiers de différentes tailles et contenant des données triées ou mélangées.
Nous avons également testé notre programme sous Windows et Linux.

## Erreurs et limites

Nous avons essayé de gérer les différentes erreurs pouvant survenir lors de l'utilisation du programme, comme les mauvaises saisies ou les problèmes d'ouverture de fichier.
Dans AGE_DATA, certains âges inhabituels peuvent apparaître à cause des données présentes dans les fichiers CSV. Seuls les genres masculin et féminin sont pris en compte.
Dans CRASH_DATA, les identifiants des véhicules doivent être numériques.

## Sources

Pour réaliser les fonctions de l'AVL, nous nous sommes aidés du cours d'Informatique 3 sur les AVL

## Auteurs

Ce projet a été réalisé par :

- HAJAR DEKHISSI
- ALEXANDRE FRANCISCO ROCHA
- ZIYAD THIERRY MOHAME TASSAN GURLE
