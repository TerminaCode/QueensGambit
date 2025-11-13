#include <stdio.h>
#include "tableau.h"

/*-----------affiche_plateau-----------*/
void plateau ( piece *tab_piece )
{
  int i,j;
  piece *p = NULL;
  printf ("  +---+---+---+---+---+---+---+---+");
  for (i = (LIGNE-1);i >= 0;i--) {
    printf ("\n%d |",i+1);
    for (j = 0;j < LIGNE; j++) {
      p = recherche_piece (i,j,tab_piece);
      affiche_piece (p);
    }
    printf ("\n  +---+---+---+---+---+---+---+---+");
  }
  printf ("\n    a   b   c   d   e   f   g   h\n");
}
/*-----------affiche_piece-----------*/
void affiche_piece (piece *p)
{
  if (p == NULL || p->status == pris)
    printf ("   |");
  else
  {
    if ( p->color == blanc )
    {
      printf (" %lc |",p->pattern);
    }
    if ( p->color == noir )
    {
      printf (" %lc |",p->pattern);
    }
  }
}
/*-----------initialise_piece-----------*/
void init_piece (piece *tab_piece)
{
  int i,j=(2*LIGNE);
  char *symbole_blanc = "tcfdrfctpppppppp";
  char *symbole_noir = "TCFDRFCTPPPPPPPP";//♔ ♕ ♖ ♗ ♘ ♙
  wchar_t list_pattern_blanc[2*8] = {L'♜',L'♞',L'♝',L'♛',L'♚',L'♝',L'♞',L'♜',L'♟',L'♟',L'♟',L'♟',L'♟',L'♟',L'♟',L'♟'};
  wchar_t list_pattern_noir[2*8] = {L'♖',L'♘',L'♗',L'♕',L'♔',L'♗',L'♘',L'♖',L'♙',L'♙',L'♙',L'♙',L'♙',L'♙',L'♙',L'♙'};
  
  for (i = 0;i < (2*LIGNE);i++) {
    tab_piece[i].symbol = symbole_blanc[i];
    tab_piece[j].symbol = symbole_noir[i];
    tab_piece[i].pattern = list_pattern_blanc[i];
    tab_piece[j].pattern = list_pattern_noir[i];
    tab_piece[i].position_dans_tab = i;
    tab_piece[j].position_dans_tab = j;
    
    tab_piece[i].color = blanc;
    tab_piece[j].color = noir;
    tab_piece[i].status = debut;
    tab_piece[j].status = debut;
    tab_piece[i].place.y = i % 8;
    tab_piece[j].place.y = i % 8;
    tab_piece[i].place.x = i / 8;
    tab_piece[j].place.x = 7 - (i / 8);
    j++;
  }
}
/*-----------recherche_piece-----------*/
piece* recherche_piece ( int x , int y , piece* tab_piece )
{
  int i;
  for (i = 0;i < NB_PIECE;i++) {
    if (x==tab_piece[i].place.x && y==tab_piece[i].place.y)
      return (tab_piece+i);
  }
  return NULL;
}
/*-----------inverse_plateau-----------*/
void inverser_plateau ( piece* tab_piece )
{
  int i,j;
  piece *p = NULL;
  printf ("  +---+---+---+---+---+---+---+---+");
  for (i = 0;i <= (LIGNE-1);i++) {
    printf ("\n%d |",i+1);
    for (j = LIGNE - 1;j >= 0; j--) {
      p = recherche_piece (i,j,tab_piece);
      affiche_piece (p);
    }
    printf ("\n  +---+---+---+---+---+---+---+---+");
  }
  printf ("\n    h   g   f   e   d   c   b   a\n");
}
