#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "joueur.h"
#include "tableau.h"
#include "autres.h"
void creer_fichier_joueur( FILE* fichier_joueur , char *nom_fichier , compte compte)
{
    fichier_joueur=fopen(nom_fichier,"w");
        
    fprintf(fichier_joueur,"Pseudo : %s\n",compte.name);
    fprintf(fichier_joueur,"MotDePasse : %s\n",compte.password);
    fprintf(fichier_joueur,"Rapid : %d elo\n",compte.elo.rapid);
    fprintf(fichier_joueur,"Blitz : %d elo\n",compte.elo.blitz);
    fprintf(fichier_joueur,"Bullet : %d elo\n",compte.elo.bullet);

    fclose(fichier_joueur);
}
void modif_nb_partie ( resultat result , joueur player , FILE* fichier_joueur );
bool joueur_existe(FILE* fichier_joueur)
{
    
    if(fichier_joueur != NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}
void ajout_joueur ( compte compte )
{
    char nom_fichier[50];
    FILE* fichier_joueur;

    
    sprintf(nom_fichier,"%s.txt",compte.name);
    
    fichier_joueur=fopen(nom_fichier,"r");
    
    if(joueur_existe(fichier_joueur))
    {
        printf("Il semble que le joueur existe deja.\n");
        fclose(fichier_joueur);
        tapez_entrer();
        premier_menu();
    }
    else
    {
        creer_fichier_joueur(fichier_joueur,nom_fichier,compte);
    }
}
void stat_pourcentage (joueur player, FILE *fichier_joueur);
void classement_joueur (FILE *fichier_joueur);
void afficher_stat (joueur player, FILE *fichier_joueur);
void afficher_profile (joueur plauyer , FILE *fichier_joueur);