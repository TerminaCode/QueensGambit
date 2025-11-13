#ifndef JOUEUR
#define JOUEUR
#include "tableau.h"
typedef enum resultat
{
  victoire,
  defaite,
  egalite
}resultat;

typedef struct elo_par_categorie
{
  int rapid;
  int blitz;
  int bullet;
}elo_par_categorie;

typedef struct nombre_partie
{
  int nb_match;
  int nb_win;
  int nb_loss;
  int nb_draw;
}nombre_partie;

typedef struct compte 
{
  char* name;
  char* password;
  elo_par_categorie elo;
  nombre_partie match;
}compte;

typedef struct joueur 
{
  char* name;
  couleur color;
  resultat result;
}joueur;

void creer_fichier_joueur( FILE* fichier_joueur , char *nom_fichier , compte compte);
bool joueur_existe(FILE* fichier_joueur);

void modif_nb_partie ( resultat result , joueur player , FILE* fichier_joueur );
void ajout_joueur ( compte compte );
void stat_pourcentage (joueur player, FILE *fichier_joueur);
void classement_joueur (FILE *fichier_joueur);
void afficher_stat (joueur player, FILE *fichier_joueur);
void afficher_profile (joueur plauyer , FILE *fichier_joueur);

#endif


  
