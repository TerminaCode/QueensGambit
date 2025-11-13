#ifndef PARTIE
#define PARTIE
#include <stdbool.h>
#include "tableau.h"
#include "deplacement.h"
/*------------typde_de_jeu-----------*/
typedef enum type_jeu
{
  rapid,
  blitz,
  bullet
}type_jeu;

position changer_position (int x,int y);
void partie_locale (piece *tab_piece);
bool fin_partie ( piece* tab_piece );
void archiver_partie ( FILE* liste_partie , piece p );
void lister_partie (FILE *liste_partie);
void analyser_partie (FILE *liste_partie);
void gestion_temps (type_jeu jeu);
void menu_avant_partie ();
is_error condition_move ( piece* tab_piece ,couleur color,piece *piece_a_deplacer,piece_deplace *p);
bool peu_piece_bouger (piece *p ,piece *tab_piece);
bool est_pate (piece *tab_piece,int blanc_noir);
bool peu_roi_bouger (piece* tab_piece,couleur color,position place_roi);
bool piece_bloque_roi (piece *p,piece* tab_piece);
#endif


