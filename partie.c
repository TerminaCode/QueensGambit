#include <stdio.h>
#include <stdlib.h>
#include "partie.h"


/*------------------parie_local------------------*/
void partie_locale (piece *tab_piece)
{  
  printf("\033[2J\033[H");
  couleur color = blanc;
  is_error error = error_false;
  int blanc_noir = 0;

  while (1) {
   if (color == blanc) {
     blanc_noir = 0;
     plateau (tab_piece);
   }
   else if (color == noir) {
     blanc_noir = 16; 
     inverser_plateau (tab_piece );
   }
    
   error = deplacement (tab_piece,color);
   color++;
   if (error == error_true) {
     color--;
   }
   color = color % 2;
   printf("\033[2J\033[H");
  }
}

/*------------------peu_piece_bouger-------------------*/
bool peu_piece_bouger (piece *p ,piece *tab_piece)
{
 int x = p->place.x , y = p->place.y;
 int signe_color = 1, possibility_number = 4;
 piece_deplace p_moved = {p->symbol,p->place};
 position place[8];

 if (p->color == noir) {
   signe_color = -1;
  }

if (p->symbol == 'p' ||p->symbol == 'P') {
 place[0] = changer_position(x+signe_color,y);
 place[1] = changer_position(x+ (2*signe_color),y);
 place[2] = changer_position(x+signe_color,y+1);
 place[3] = changer_position(x+signe_color,y-1);
}
 else if (p->symbol == 't' ||p->symbol == 'T') {
 place[0] = changer_position(x+1,y);
 place[1] = changer_position(x-1,y);
 place[2] = changer_position(x,y+1);
 place[3] = changer_position(x,y-1);
}
 else if (p->symbol == 'f' ||p->symbol == 'F') {
 place[0] = changer_position(x+1,y+1);
 place[1] = changer_position(x-1,y-1);
 place[2] = changer_position(x+1,y-1);
 place[3] = changer_position(x-1,y+1);
}
else if (p->symbol == 'c' ||p->symbol == 'C') {
 place[0] = changer_position(x+2,y+1);
 place[1] = changer_position(x+1,y+2);
 place[2] = changer_position(x-1,y+2);
 place[3] = changer_position(x-2,y+1);
 place[4] = changer_position(x-2,y-1);
 place[5] = changer_position(x-1,y-2);
 place[6] = changer_position(x+1,y-2);
 place[7] = changer_position(x+2,y-1);
 possibility_number = 8;
}
else if (p->symbol == 'r' ||p->symbol == 'R') {
 place[0] = changer_position(x+1,y);
 place[1] = changer_position(x+1,y+1);
 place[2] = changer_position(x,y+1);
 place[3] = changer_position(x-1,y+1);
 place[4] = changer_position(x-1,y);
 place[5] = changer_position(x-1,y-1);
 place[6] = changer_position(x,y-1);
 place[7] = changer_position(x+1,y-1);
 possibility_number = 8;
}
else if (p->symbol == 'd' ||p->symbol == 'D') {
 place[0] = changer_position(x+1,y);
 place[1] = changer_position(x-1,y);
 place[2] = changer_position(x,y+1);
 place[3] = changer_position(x,y-1);
 place[4] = changer_position(x+1,y+1);
 place[5] = changer_position(x-1,y-1);
 place[6] = changer_position(x+1,y-1);
 place[7] = changer_position(x-1,y+1);
 possibility_number = 8;
}
else {
  return false; 
}

 for (int i=0;i < possibility_number;i++) {
   p_moved.place_dest = place[i];
   if (place[i].x < 0 ||place[i].x > 7 ||place[i].y < 0 ||place[i].y > 7)
     continue;
  
   if (condition_move(tab_piece,p->color,p,&p_moved) == error_false) {
     if (p->symbol == 'r' ||p->symbol == 'R') { 
       if (peu_roi_bouger(tab_piece,p->color,p_moved.place_dest) == true)
         return true;
       else
	 continue;
     }
     else {
       if (piece_bloque_roi(p,tab_piece) == true)
	 return false;
     }
     return true;
   }
 }
 return false;
}
/*------------------pate-------------------*/
bool est_pate (piece *tab_piece,int blanc_noir)
{
 position place_taken = {-1,-1};
 piece *roi = (tab_piece + 4 + blanc_noir);
  if (peu_piece_bouger(roi,tab_piece) == false) {
    for (int i = 0;i < 16;i++) {
      if (peu_piece_bouger(&tab_piece[i],tab_piece) == true && (tab_piece[i].place.x != -1 && tab_piece[i].place.y != -1)) {
        return false;
      }
    }
  }
  else {
    return false;
  }

  return true;
}
/*-----------condition_deplacement-----------*/
is_error condition_move ( piece* tab_piece ,couleur color,piece *piece_a_deplacer,piece_deplace *p)
{
  position liste_choix_possible[3];
  bool is_rock = false;
  
  int blanc_noir = 0, x = 0; /*modif*/
  
  if (color == blanc) {
    blanc_noir = 0;
  }
  else if (color == noir) {
    blanc_noir = (2*LIGNE);
  }  

  piece_a_deplacer = appel_fonction (piece_a_deplacer->symbol,piece_a_deplacer,*p,tab_piece,piece_a_deplacer->position_dans_tab);
  piece *piece_dest = recherche_piece (p->place_dest.x,p->place_dest.y,tab_piece);

  bool is_taken = prend_piece (piece_a_deplacer,p->place_dest,tab_piece);  
  if (piece_a_deplacer == NULL || is_taken == false || (p->place_dest.x == -1 && p->place_dest.y == -1)) {
     if (is_taken == true &&piece_dest != NULL) {
       piece_dest->place = p->place_dest;
     } 
     return error_true;
  }

  if (is_taken == true &&piece_dest != NULL) {
     piece_dest->place = p->place_dest;
  } 
  return error_false;
}
/*-----------changer_position-----------*/
position changer_position (int x,int y)
{
   position p = {x,y};
   return p;
}
/*-----------peu_roi_bouger-----------*/
bool peu_roi_bouger (piece* tab_piece,couleur color,position place_roi)
{
   piece *roi = tab_piece + 4;
   position vrai_place_roi = roi->place;
   piece_deplace roi_cible = {roi->symbol,place_roi};
   int couleur_adversaire = 0;

   if (color == blanc) {
      roi  = tab_piece + 4;
      couleur_adversaire = 16;
   }
   else if (color == noir){
      roi = tab_piece + 4 + 16;
      couleur_adversaire = 0;
   }
   vrai_place_roi = roi->place;
   roi->place = place_roi;

   for (int i=0;i < 16;i++) {
      if (condition_move(tab_piece,roi->color,&tab_piece[i+couleur_adversaire],&roi_cible) == error_false) {
	if (tab_piece[i+couleur_adversaire].place.x != -1 &&tab_piece[i+couleur_adversaire].place.y != -1) {
	  printf ("%c\n",tab_piece[i+couleur_adversaire].symbol);
          roi->place = vrai_place_roi;   
	  return false;
	}
      }
   }
   roi->place = vrai_place_roi;   
   return true;
}
/*-----------piece_bloque_roi-----------*/
bool piece_bloque_roi (piece *p,piece* tab_piece)
{
  piece *p_menace = NULL;
  piece *roi = NULL;
  piece *piece_a_deplacer;
  piece_deplace p_moved;
  int couleur_adversaire;
  char symbol;

   if (p->color == blanc) {
      roi  = tab_piece + 4;
      couleur_adversaire = 16;
   }
   else if (p->color == noir){
      roi = tab_piece + 4 + 16;
      couleur_adversaire = 0;
   }

  p_moved.place_dest = p->place;
  for (int i=0;i < 8;i++) {
    p_menace = tab_piece + i + couleur_adversaire;
    symbol = p_menace->symbol;
    p_moved.symbol = symbol;
    if (symbol == 't' ||symbol == 'T' ||symbol == 'c' ||symbol == 'C' ||symbol == 'd'  ||symbol == 'D') {
      if (condition_move(tab_piece,p_menace->color,p_menace,&p_moved) == error_false) {
	    printf ("menace peut manger piece\n");
        p_moved.place_dest = roi->place;
        if (condition_move(tab_piece,p_menace->color,p_menace,&p_moved) == error_true) {
	    printf ("menace ne peut pas manger roi\n");
          position vrai_position_piece = p->place;
          p->place = changer_position (-1,-1);
	  printf ("je ne suis pas dans le if %d %d\n",vrai_position_piece.x,vrai_position_piece.y);
          if (condition_move(tab_piece,p_menace->color,p_menace,&p_moved) == error_false) {
	    p->place = vrai_position_piece;
	    printf ("je suis dans le if %d %d\n",vrai_position_piece.x,vrai_position_piece.y);
	    return true;
	  }
	  p->place = vrai_position_piece;
	}
      }
    }
  }
  return false;
}
