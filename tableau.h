#ifndef TABLEAU
#define TABLEAU
#include <stddef.h>
#include <wchar.h>
#include <locale.h>

#define LIGNE 8
#define NB_PIECE 32
/*------------couleur-----------*/
typedef enum couleur 
{
  blanc,
  noir
}couleur;
/*------------etat_du_roi-----------*/
typedef enum etat_roi
{
  en_danger,
  sans_danger
}etat_roi;
/*------------statut_piece-----------*/
typedef enum statut
{
  deplacee,
  debut,
  pris
}statut;
/*------------definition_position-----------*/
typedef struct position
{
  int x;
  int y;
}position;
/*------------definition_piece-----------*/
typedef struct piece
{
  char symbol;
  wchar_t pattern;
  position place;
  statut status;
  couleur color;
  int position_dans_tab;
}piece;

void plateau ( piece* tab_piece );
void affiche_piece (piece *p);
piece* recherche_piece ( int x , int y , piece* tab_piece );
void init_piece (piece *tab_piece);
void inverser_plateau ( piece* tab_piece );
#endif

