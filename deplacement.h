#ifndef MOUVEMENT
#define MOUVEMENT
#include "tableau.h"
typedef struct piece_deplace
{
  char symbol;
  position place_dest;
}piece_deplace;

typedef enum is_error
{
  error_true,
  error_false
}is_error;
#include "partie.h"

char get_symbole (char *dest);
position get_position (char *dest);
is_error deplacement ( piece* tab_piece ,couleur color);
is_error condition_deplacement ( piece* tab_piece ,couleur color,piece **piece_a_deplacer,piece_deplace *p);
piece* recupere_piece_possible (piece_deplace *p,piece *tab_piece,int blanc_noir,piece *piece_a_deplacer,position *liste_choix_possible,int *x,bool *is_rock);
piece* choisir_piece_a_deplacer (position *liste_choix_possible,piece *piece_a_deplacer,piece *tab_piece,int x);
piece* pion (piece *piece_depart, piece_deplace p , piece *tab_piece);
piece* tour (piece *piece_depart, piece_deplace p,piece *tab_piece,int i);
piece* cavalier (piece *piece_depart, piece_deplace p);
piece* fou (piece *piece_depart, piece_deplace p,piece* tab_piece , int i);
piece* dame (piece *piece_depart, piece_deplace p,piece *tab_piece,int i);
piece* roi (piece *piece_depart, piece_deplace p);
void roi_en_danger ( piece p , piece* roi_adverse );
piece* promotion_pion (piece *piece_depart);
bool rock (piece_deplace p, int blanc_noir ,piece *tab_piece);
piece* appel_fonction (char symbole,piece *piece_depart, piece_deplace p,piece *tab_piece,int i);
bool condition_rock (piece_deplace p, int blanc_noir ,piece *tab_piece,int y_src,int y_roi,int y_tour);
int prend_piece (piece *p_depart,position place_dest,piece *tab_piece);
void modif_statut (piece *p);
piece* condition_tour (piece *piece_depart, piece_deplace p,piece *tab_piece,int i); 
piece* condition_fou (piece *piece_depart, piece_deplace p,piece *tab_piece,int i);

#endif 
