#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "deplacement.h"
/*-----------deplace_les_piece-----------*/
is_error deplacement ( piece* tab_piece ,couleur color)
{
  piece_deplace p;
  piece *piece_a_deplacer = NULL;
  is_error error = error_true;
  
  error = condition_deplacement (tab_piece ,color,&piece_a_deplacer,&p);
  if (error == error_false) {
    modif_statut (piece_a_deplacer);
    piece_a_deplacer->place = p.place_dest;
    return error_false;
  }
  return error_true;
}
/*-----------condition_deplacement-----------*/
is_error condition_deplacement ( piece* tab_piece ,couleur color,piece **piece_a_deplacer,piece_deplace *p)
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

  *piece_a_deplacer = recupere_piece_possible (p,tab_piece,blanc_noir,*piece_a_deplacer,liste_choix_possible,&x,&is_rock);
  *piece_a_deplacer = choisir_piece_a_deplacer (liste_choix_possible,*piece_a_deplacer,tab_piece,x);
  if (is_rock == true)
    return error_false;
  
  bool is_taken = prend_piece (*piece_a_deplacer,p->place_dest,tab_piece);  
  if (*piece_a_deplacer == NULL || is_taken == false || (p->place_dest.x == -1 && p->place_dest.y == -1)) {
     return error_true;
  }
  return error_false;
}
/*-----------recupere_piece_possible-----------*/
piece* recupere_piece_possible (piece_deplace *p,piece *tab_piece,int blanc_noir,piece *piece_a_deplacer,position *liste_choix_possible,int *x,bool *is_rock)
{
  char dest[5];
  piece *possible_deplacer = NULL;
  char asci_a = 'a',asci_A = 'A';
  char maj_min_asci = asci_A - asci_a;

    printf ("\ndeplacement : ");
    scanf ("%s",dest);
    p->place_dest = get_position (dest);
    p->symbol = get_symbole (dest);
    if (p->symbol == 'o' ||p->symbol == 'O') {
     *is_rock = rock (*p,blanc_noir,tab_piece);
    }
    
    for (int i=0;i < (2*LIGNE);i++) {
      if (fabs(tab_piece[i + blanc_noir].symbol - p->symbol) == fabs(maj_min_asci) || tab_piece[i + blanc_noir].symbol == p->symbol) { /*modif*/
        
        piece_a_deplacer = appel_fonction (p->symbol,tab_piece+i+blanc_noir,*p,tab_piece,i+blanc_noir); /*modif*/
        if (piece_a_deplacer != NULL) {
          possible_deplacer = piece_a_deplacer;
          liste_choix_possible[*x] = piece_a_deplacer->place;
          piece_a_deplacer = NULL;
          (*x)++;
          if (*x == 2)
            break;
        }
      }
    }
    piece_a_deplacer = possible_deplacer;
}
/*-----------choisir_piece_a_deplacer-----------*/
piece* choisir_piece_a_deplacer (position *liste_choix_possible,piece *piece_a_deplacer,piece *tab_piece,int x)
{
  char dest[5];
  position place_choix;

  origine :
  if (x > 1) {
    printf ("piece : ");
    scanf ("%s",dest);
    place_choix = get_position (dest);
    
    if ((place_choix.y != liste_choix_possible[0].y) ||(place_choix.x != liste_choix_possible[0].x)) {
      if (place_choix.x != liste_choix_possible[1].x ||place_choix.y != liste_choix_possible[1].y) {
        goto origine;
      }
    }
    piece_a_deplacer = recherche_piece (place_choix.x,place_choix.y,tab_piece);
  }
  return piece_a_deplacer;
}

/*-----------recupere_position_destination-----------*/
position get_position (char *dest)
{
  char ligne,colonne,symbole_a = 'a';
  position place = {-1,-1};
  
  if (strcmp(dest,"oo") == 0 ||strcmp(dest,"ooo") == 0) {
    position place = {-2,-2};
    return place;
  }
  
    ligne = dest[2];
    colonne = dest[1];
  //---------------------------------------
  if ((colonne % symbole_a) > 7 || (atoi(&ligne)-1) > 7) {
    printf ("\ncette position n'est pas dans le plateau\n");
    return place;
  }
  place.x = atoi(&ligne);
  place.x = place.x - 1;
  place.y = colonne % symbole_a;
  return place;
}
/*-----------recupere_symbole_piece-----------*/
char get_symbole ( char *dest )
{
  int i , non_symbole = 0;
  char *piece_symbole = "tcfdrpTCFDRP";
  
  if (strcmp(dest,"oo") == 0 )
    return 'o';
  else if (strcmp(dest,"ooo") == 0 )
    return 'O';
  
  for ( i=0 ; i <= strlen(piece_symbole) - 1 ; i++) {
    if ( dest[0] != piece_symbole[i] ) {
      non_symbole++;
    }
    else {
      return dest[0] ;
    }
  }
  if ( non_symbole == 12 ) {
    return 'z';
  }
}
/*-----------appel_fonction-----------*/
piece* appel_fonction (char symbole,piece *piece_depart, piece_deplace p,piece *tab_piece,int i)
{
  piece* piece_a_deplacer = NULL;
   if (symbole == 't' || symbole == 'T') {
    piece_a_deplacer = tour (piece_depart,p,tab_piece,i);
    return piece_a_deplacer;
   }
   else if (symbole == 'p' || symbole == 'P') {
    piece_a_deplacer = pion (piece_depart,p,tab_piece);
    return piece_a_deplacer;
   }
   else if (symbole == 'f' || symbole == 'F') {
    piece_a_deplacer = fou (piece_depart,p,tab_piece,i);
    return piece_a_deplacer;
   }
   else if (symbole == 'c' || symbole == 'C') {
    piece_a_deplacer = cavalier (piece_depart,p);
    return piece_a_deplacer;
   }
   else if (symbole == 'd' || symbole == 'D') {
    piece_a_deplacer = dame (piece_depart,p,tab_piece,i);
    return piece_a_deplacer;
   }
   else if (symbole == 'r' || symbole == 'R') {
    piece_a_deplacer = roi (piece_depart,p);
    return piece_a_deplacer;
   }
   else {
    return NULL;
   }
}
/*-----------deplacemet_tour-----------*/
piece* tour (piece *piece_depart, piece_deplace p,piece *tab_piece,int i)
{
  if (piece_depart->place.x != p.place_dest.x && piece_depart->place.y != p.place_dest.y) {
    return NULL;
  }
  piece_depart = condition_tour (piece_depart,p,tab_piece,i);
  return piece_depart;
}
/*-----------deplacemet_pion-----------*/
piece* pion (piece *piece_depart, piece_deplace p , piece *tab_piece) /*modif*/
{
  int i,signe;
  piece *piece_devant = NULL;
  if (piece_depart->color == blanc)
    signe = 1;
  else if (piece_depart->color == noir) {
    signe = -1;
  }
  if (piece_depart->status == deplacee && (piece_depart->place.x + (signe*2)) == p.place_dest.x ) {
    return NULL;
  }
  
  for( i=0 ; i<=2 ; i++ ) {
    if ( (p.place_dest.x == piece_depart->place.x + (signe * i)) && (p.place_dest.y == piece_depart->place.y) ) {
       if (i > 0) {
         piece_devant = recherche_piece (piece_depart->place.x + (signe*i),piece_depart->place.y,tab_piece );
         if (piece_devant != NULL) {
           return NULL;
         }
       }
       piece_devant = NULL;
       if (i == 2) {
         piece_devant = recherche_piece (piece_depart->place.x + (signe*1),piece_depart->place.y,tab_piece );
         if (piece_devant != NULL)
           return NULL;
       }
       return piece_depart;
    }
  }
  
  int ydest_ysrc;
  ydest_ysrc = fabs(p.place_dest.y - piece_depart->place.y);
  if (ydest_ysrc == 1 && (p.place_dest.x == piece_depart->place.x + signe)) {
    piece *case_dest = recherche_piece (p.place_dest.x,p.place_dest.y,tab_piece);
    if (case_dest != NULL && case_dest->color != piece_depart->color)
      return  piece_depart;
  }
  
  return NULL;
}
/*-----------deplacemet_fou------------*/
piece* fou (piece *piece_depart, piece_deplace p,piece* tab_piece , int i)
{
  int m,n;
  m= p.place_dest.x - piece_depart->place.x;
  n= p.place_dest.y - piece_depart->place.y;

  if ( fabs(m) != fabs(n) ||  m == 0 || n == 0 ) {
    return NULL;
  }
  piece_depart = condition_fou (piece_depart,p,tab_piece,i);  

  return piece_depart;
}
/*---------deplacemet_cavalier---------*/
piece* cavalier (piece *piece_depart, piece_deplace p)
{
  int m,n,reste;
  m= p.place_dest.x - piece_depart->place.x;
  n= p.place_dest.y - piece_depart->place.y;
   
  m = fabs(m);
  n = fabs(n);
  reste = n - m;
  reste = fabs(reste);
   
  if ( reste != 1 || (m != 2 && m != 1) || (n != 1 && n != 2) ) {
    return NULL;
  }
  return piece_depart;
}
/*----------deplacemet_dame------------*/
piece* dame (piece *piece_depart, piece_deplace p,piece *tab_piece,int i)
{
  int m,n;
  m= p.place_dest.x - piece_depart->place.x;
  n= p.place_dest.y - piece_depart->place.y;

  if ( ( fabs(m) != fabs(n) ||  m == 0 || n == 0 ) && ( piece_depart->place.x != p.place_dest.x && piece_depart->place.y != p.place_dest.y ) ) {
    return NULL;
  }
  
  if ( fabs(m) != fabs(n) ||  m == 0 || n == 0 ) {
    piece_depart = condition_tour (piece_depart,p,tab_piece,i);
  }
  else {
    piece_depart = condition_fou (piece_depart,p,tab_piece,i);
  }
  return piece_depart;
}
/*------------deplacemet_roi-----------*/
piece* roi (piece *piece_depart, piece_deplace p)
{
  int m,n;
  m= p.place_dest.x - piece_depart->place.x;
  n= p.place_dest.y - piece_depart->place.y;
   
  m = fabs(m);
  n = fabs(n);
   
  if ( ( m != 1 && m != 0 ) || ( n != 1 && n != 0 ) || ( m==0 && n==0 ) ) {
    return NULL;
  }
  return piece_depart;
}
/*---------prend_piece---------*/
int prend_piece (piece *p_depart,position place_dest,piece *tab_piece)
{
  piece *piece_dest = NULL;
  piece_dest = recherche_piece (place_dest.x,place_dest.y,tab_piece);
  if (p_depart == NULL)
    return false;
  
  if (piece_dest != NULL) {
    if (p_depart->color == piece_dest->color) {
      return false;
    }

    piece_dest->place.x = -1;
    piece_dest->place.y = -1;
    return true;
  }
  return 2;
}
/*---------modifie_le_statut---------*/
void modif_statut (piece *p)
{
  p->status = deplacee;
}
/*---------condition_tour---------*/
piece* condition_tour (piece *piece_depart, piece_deplace p,piece *tab_piece,int i)
{
  int j;
  for ( j=0 ; j < (4*LIGNE) ; j++) {
    if ( j == i ) {
      continue;
    }
    
    if ( (p.place_dest.x - piece_depart->place.x) > 0 && tab_piece[j].place.y == p.place_dest.y ) {
      if ( tab_piece[j].place.y == p.place_dest.y && fabs(p.place_dest.x - piece_depart->place.x)  > fabs(tab_piece[j].place.x - piece_depart->place.x) && (tab_piece[j].place.x - piece_depart->place.x) > 0) {
        return NULL;
      }
    }
    
    if ( (p.place_dest.x - piece_depart->place.x) < 0 && tab_piece[j].place.y == p.place_dest.y ) {
      if ( tab_piece[j].place.y == p.place_dest.y && fabs(p.place_dest.x - piece_depart->place.x)  > fabs(tab_piece[j].place.x - piece_depart->place.x) && (tab_piece[j].place.x - piece_depart->place.x) < 0) {
        return NULL;
      }
    }
    
    if ( (p.place_dest.y - piece_depart->place.y) > 0 && tab_piece[j].place.x == p.place_dest.x ) {
      if ( tab_piece[j].place.x == p.place_dest.x && fabs(p.place_dest.y - piece_depart->place.y)  > fabs(tab_piece[j].place.y - piece_depart->place.y) && (tab_piece[j].place.y - piece_depart->place.y) > 0) {
        return NULL;
      }
    }
    
    if ( (p.place_dest.y - piece_depart->place.y) < 0 && tab_piece[j].place.x == p.place_dest.x ) {
      if ( tab_piece[j].place.x == p.place_dest.x && fabs(p.place_dest.y - piece_depart->place.y)  > fabs(tab_piece[j].place.y - piece_depart->place.y) && (tab_piece[j].place.y - piece_depart->place.y) < 0) {
        return NULL;
      }
    }
  }
  return piece_depart;
}
/*---------condition_fou---------*/
piece* condition_fou (piece *piece_depart, piece_deplace p,piece *tab_piece,int i)
{
  int j,M,N,m;
  m= p.place_dest.x - piece_depart->place.x;
  for ( j=0 ; j < (4*LIGNE) ; j++) {
    if ( p.place_dest.x < piece_depart->place.x && p.place_dest.y > piece_depart->place.y ) {
      if ( tab_piece[j].place.x < piece_depart->place.x && tab_piece[j].place.y > piece_depart->place.y ) {
        M = tab_piece[j].place.x - piece_depart->place.x;
        N = tab_piece[j].place.y - piece_depart->place.y;
        if ( (fabs(M) == fabs(N) ) && ( fabs(M) < fabs(m) ) ) { 
          return NULL ;
        }
      }
    }
    if ( p.place_dest.x < piece_depart->place.x && p.place_dest.y < piece_depart->place.y ) {
      if ( tab_piece[j].place.x < piece_depart->place.x && tab_piece[j].place.y < piece_depart->place.y ) {
        M = tab_piece[j].place.x - piece_depart->place.x;
        N = tab_piece[j].place.y - piece_depart->place.y;
        if ( (fabs(M) == fabs(N) ) && ( fabs(M) < fabs(m) ) ) { 
          return NULL ;
        }
      }
    }
    if ( p.place_dest.x > piece_depart->place.x && p.place_dest.y > piece_depart->place.y ) {
      if ( tab_piece[j].place.x > piece_depart->place.x && tab_piece[j].place.y > piece_depart->place.y ) {
        M = tab_piece[j].place.x - piece_depart->place.x;
        N = tab_piece[j].place.y - piece_depart->place.y;
        if ( (fabs(M) == fabs(N) ) && ( fabs(M) < fabs(m) ) ) { 
          return NULL ;
        }
      }
    }
    if ( p.place_dest.x > piece_depart->place.x && p.place_dest.y < piece_depart->place.y ) {
      if ( tab_piece[j].place.x > piece_depart->place.x && tab_piece[j].place.y < piece_depart->place.y ) {
        M = tab_piece[j].place.x - piece_depart->place.x;
        N = tab_piece[j].place.y - piece_depart->place.y;
        if ( (fabs(M) == fabs(N)) && ( fabs(M) < fabs(m) ) ) {  
          return NULL ;
        }
      }
    }
  }
  return piece_depart;
}

/*---------rock---------*/
bool rock (piece_deplace p, int blanc_noir ,piece *tab_piece)
{
  bool retour = false;
  if (p.symbol == 'o') {
    return condition_rock (p,blanc_noir ,tab_piece,7,2,-2);
  }
  else if (p.symbol == 'O') {
    return condition_rock (p,blanc_noir ,tab_piece,0,-2,3);
  }
  return false;
}
/*----------condition_rock---------*/
bool condition_rock (piece_deplace p, int blanc_noir ,piece *tab_piece,int y_src,int y_roi,int y_tour)
{
  piece* roi = NULL;
  piece* tour = NULL;
  char roi_symbol = 'r', tour_symbol = 't';
  int x;
  
  if (blanc_noir == 0) {
    x = 0;
  }
  else {
    x = 7;
    roi_symbol = 'R';
    tour_symbol = 'T';
  }

    roi = recherche_piece (x,4,tab_piece );
    tour = recherche_piece (x,y_src,tab_piece );
    if (roi != NULL &&tour != NULL) {
      if ((roi->symbol == roi_symbol) && (tour->symbol == tour_symbol)) {
        if (roi->status == debut && tour->status == debut) {
          position place_tour = {tour->place.x,tour->place.y + y_tour};
          piece_deplace p = {tour->symbol,place_tour};
          piece* dest = recherche_piece (p.place_dest.x,p.place_dest.y,tab_piece);
          tour = condition_tour (tour,p,tab_piece,blanc_noir + y_src);
          if (tour == NULL ||dest != NULL) {
             printf ("blabla\n");
            return false;
          }
          roi->place.y = roi->place.y + y_roi;
          tour->place.y = tour->place.y + y_tour;
          return true;
        }
      }
    }
    return false;
}

/*----------promotion_pion---------*/
piece* promotion_pion (piece *piece_depart)
{
  int signe=0 , i , pass=0 ;
  char* promotion = "dtfcDTFC" , choix ;
  wchar_t list_pattern [8] = {L'♛',L'♜',L'♝',L'♞',L'♕',L'♖',L'♗',L'♘'};
  if ( piece_depart->color == blanc ) {
    signe = 0 ;
  }
  if ( piece_depart->color == noir ){
    signe = 4 ;
  }
  printf("\npromouvoir :" );
  for ( i = 0 + signe ; i<= 3 + signe ; i++ ) {
    printf(" %c ",promotion[i]);
  }
  printf("\n=> ");
  while ( pass != 1 ) {
    scanf("%s",&choix);
    if ( piece_depart->color == blanc ) {
      signe = 0 ;
    }
    if ( piece_depart->color == noir ) {
      signe = 4 ;
    }
    if ( choix == 'd' || choix == 'D' ) {
      piece_depart->symbol = promotion[0+signe];
      piece_depart->pattern = list_pattern[0+signe];
      pass = 1 ;
    }
    else if ( choix == 't' || choix == 'T' ) {
      piece_depart->symbol = promotion[1+signe];
      piece_depart->pattern = list_pattern[1+signe];
      pass = 1 ;
    }
    else if ( choix == 'f' || choix == 'F' ) {
      piece_depart->symbol = promotion[2+signe];
      piece_depart->pattern = list_pattern[2+signe];
      pass = 1 ;
    }
    else if ( choix == 'c' || choix == 'C' ) {
      piece_depart->symbol = promotion[3+signe];
      piece_depart->pattern = list_pattern[3+signe];
      pass = 1 ;
    }
    else {
      printf("le choix est invalide\n=>");
    }
  }
  return piece_depart;
}
