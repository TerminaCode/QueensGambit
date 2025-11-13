#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <termios.h>
#include <unistd.h>
#include "partie.h"
#include "tableau.h"
#include "joueur.h"
#include "deplacement.h"
#include "autres.h"

void titre()
{
    printf("+---+---+---+---+---+---+---+---+---+---+\n");
    printf("|   __        __  __ _  _ xx  ___       |\n");
    printf("+  /  \\ /  \\ |__ |__ |\\ |  / (__        +\n");
    printf("|  \\__X \\__/ |__ |__ | \\|    ___)       |\n");
    printf("+       __   __   _   _   __  ___ ___   +\n");
    printf("|      /  ' /__\\ | \\ / | |__)  |   T    |\n");
    printf("+      \\__7 \\  / |  V  | |__) _|_  |    +\n");
    printf("|        _____             _____        |\n");
    printf("+---+---+  X  +---+---+---+  X  +---+---+\n");
    printf("| T | C |  X  |   | P |   |  X  | F | D |\n");
    printf("+---+---+  X  +---+---+---+  X  +---+---+\n");
    printf("|          X  | p | p |   |  X          |\n");
    printf("+---+---+  X  +---+---+---+  X  +---+---+\n");
    printf("| d | r |  X  |   |   |   |  X  | f | c |\n");
    printf("+---+---+__X__+---+---+---+__X__+---+---+\n");
    printf("\n");
}
void boite(char *ecriture)
{
    char espace=' ';
    int nbrchar=0,reste=0,div1=0,div2=0;
    printf("        +---+---+---+---+---+---+\n");
    printf("        |");
    nbrchar=strlen(ecriture);
    reste = 23 - nbrchar;
    div1=reste/2;
    if((reste % 2) != 0)
    {
        div2=div1+1;
    }
    else
    {
        div2=div1;
    }
    while(div1>0)
    {
        printf("%c",espace);
        div1--;
    }
    printf("%s",ecriture);
    while(div2>0)
    {
        printf("%c",espace);
        div2--;
    }
    printf("|\n");
    printf("        +---+---+---+---+---+---+\n");
    printf("\n");
}
void boite2(char *ecriture,char *ecriture2)
{
    char espace=' ';
    int nbrchar=0,reste=0,reste2=0,div1=0,div2=0,div3=0,div4=0;
    printf("  +---+---+---+---+    +---+---+---+---+\n");
    printf("  |");
    nbrchar=strlen(ecriture);
    reste = 23 - 8 - nbrchar;
    div1=reste/2;
    if((reste % 2) != 0)
    {
        div2=div1+1;
    }
    else
    {
        div2=div1;
    }
    while(div2>0)
    {
        printf("%c",espace);
        div2--;
    }
    printf("%s",ecriture);
    while(div1>0)
    {
        printf("%c",espace);
        div1--;
    }

    printf("|    |");

    nbrchar=strlen(ecriture2);
    reste2 = 23 - 8 - nbrchar;
    div3=reste2/2;
    if((reste2 % 2) != 0)
    {
        div4=div3+1;
    }
    else
    {
        div4=div3;
    }
    while(div3>0)
    {
        printf("%c",espace);
        div3--;
    }
    printf("%s",ecriture2);
    while(div4>0)
    {
        printf("%c",espace);
        div4--;
    }
    printf("|\n");
    printf("  +---+---+---+---+    +---+---+---+---+\n");
    printf("\n");
}
char* asterisk_char( char *ecriture )
{
    int nbrchar=strlen(ecriture);
    char *resultat;
    resultat=malloc(nbrchar*sizeof(char));
    for(int i=0;i<nbrchar;i++)
    {
        *(resultat + i)='*';
    }
    return resultat;
}
void getPassword(char *buffer, int size)
{
    struct termios old_term, new_term;
    int i = 0;
    char c;

    //Sauvegarder les parametres du terminal
    tcgetattr(STDIN_FILENO, &old_term);
    new_term = old_term;

    // Desactiver l'echo
    new_term.c_lflag &= ~(ECHO | ECHONL);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_term);

    // Lire caractere par caractere
    while(i < size - 1)
    {
        c = getchar();

        if (c == '\n' || c == '\r')
        {
            break;
        }
        else if (c == 127 || c == 8) //Backspace
        {
            if(i > 0)
            {
                i--;
                printf("\b \b"); // Effacer l'asterisque
            }
        }
        else
        {
            buffer[i++] = c;
            printf("*"); // Afficher un asterisque
        }
    }

    buffer[i] = '\0';
    printf("\n");

    // Restaurer les parametres du terminal
    tcsetattr(STDIN_FILENO, TCSANOW, &old_term);
}

void premier_menu()
{
    char ecriture[18],phrase[20];
    int repeter=0;
    titre();
    strcpy(ecriture,"S'inscrire");
    boite(ecriture);
    strcpy(ecriture,"Connexion");
    boite(ecriture);
    strcpy(ecriture,"Aide");
    boite(ecriture);
    strcpy(ecriture,"Quitter");
    boite(ecriture);
    printf("\n\n-->Saisissez votre choix:   ");

    do
    {
        scanf("%s",phrase);
        printf("\033[2J\033[H");
        if(strcmp(phrase,"s'inscrire")==0 || strcmp(phrase,"S'inscrire")==0)
        {
            repeter=1;
            creer_compte ();
        }
        else if(strcmp(phrase,"connexion")==0 || strcmp(phrase,"Connexion")==0)
        {
            repeter=1;
            se_connecter ( );
        }
        else if(strcmp(phrase,"Aide")==0 || strcmp(phrase,"aide")==0)
        {
            repeter=1;
        }
        else if(strcmp(phrase,"quitter")==0 || strcmp(phrase,"Quitter")==0)
        {
            printf("A bientot!\n");
            repeter=1;
            exit(0);
        }
        else
        {
            printf("Ceci n'est pas une option ou incorrectement saisi,resaisissez..\n");
            strcpy(ecriture,"S'inscrire");
            boite(ecriture);
            strcpy(ecriture,"Connexion");
            boite(ecriture);
            strcpy(ecriture,"Aide");
            boite(ecriture);
            strcpy(ecriture,"Quitter");
            boite(ecriture);
            printf("\n\n-->Saisissez votre choix:   ");
        }
    } while (repeter==0);
}
void menu_apres_connection ()
{
    char phrase[20],ecriture[18];
    int repeter=0;
    strcpy(ecriture,"Jouer");
    boite(ecriture);
    strcpy(ecriture,"Profil");
    boite(ecriture);
    strcpy(ecriture,"Analyser parties");
    boite(ecriture);
    strcpy(ecriture,"VS bot");
    boite(ecriture);
    strcpy(ecriture,"type de partie");
    boite(ecriture);
    strcpy(ecriture,"Lecon");
    boite(ecriture);
    strcpy(ecriture,"Manuel");
    boite(ecriture);
    strcpy(ecriture,"Deconnexion");
    boite(ecriture);
    printf("\n\n-->Saisissez votre choix:   ");
    
    do
    {
        scanf("%s",phrase);
        if(strcmp(phrase,"Jouer")==0 || strcmp(phrase,"jouer")==0)
        {
            repeter=1;
            jouer();
        }
        else if(strcmp(phrase,"profil")==0 || strcmp(phrase,"Profil")==0)
        {
            repeter=1;
        }
        else if(strcmp(phrase,"Analyser parties")==0 || strcmp(phrase,"analyser parties")==0)
        {
            repeter=1;
        }
        else if(strcmp(phrase,"VS bot")==0 || strcmp(phrase,"Vs bot")==0 || strcmp(phrase,"vs bot")==0)
        {
            repeter=1;
        }
        else if(strcmp(phrase,"type")==0 || strcmp(phrase,"Type de partie")==0)
        {
            scanf("%s",phrase);
            if(strcmp(phrase,"de")==0)
            {
                scanf("%s",phrase);
                if(strcmp(phrase,"partie")==0)
                {
                    repeter=1;
                    type_de_partie();   
                }
            }
        }
        else if(strcmp(phrase,"Lecon")==0 || strcmp(phrase,"lecon")==0)
        {
            repeter=1;
        }
        else if(strcmp(phrase,"manuel")==0 || strcmp(phrase,"Manuel")==0)
        {
            repeter=1;
            
            manuel();
        }
        else if(strcmp(phrase,"deconnexion")==0 || strcmp(phrase,"Deconnexion")==0 )
        {
            repeter=1;
            printf("\033[2J\033[H");
            premier_menu();
        }
        else
        {
            printf("Ceci n'est pas une option ou incorrectement saisi,resaisissez..\n");
        }
    } while (repeter==0);
}
void jouer()
{
    char phrase[20],ecriture[18];
    int repeter=0;
    printf("\033[2J\033[H");
    strcpy(ecriture,"Local");
    boite(ecriture);
    strcpy(ecriture,"En Ligne");
    boite(ecriture);
    strcpy(ecriture,"<- Precedent");
    boite(ecriture);
    printf("\n\n-->Saisissez votre choix:   ");
    
    piece tab_piece[32];
    do
    {
        scanf("%s",phrase);
        if(strcmp(phrase,"local")==0 || strcmp(phrase,"Local")==0)
        {
            printf("\033[2J\033[H");
            init_piece (tab_piece);
            partie_locale (tab_piece);
            repeter=1;
        }
        else if(strcmp(phrase,"en")==0 || strcmp(phrase,"En")==0)
        {
            scanf("%s",phrase);
            if(strcmp(phrase,"ligne")==0 || strcmp(phrase,"Ligne")==0)
            {
                repeter=1;
            }
        }
        else if(strcmp(phrase,"precedent")==0 || strcmp(phrase,"Precedent")==0)
        {
            repeter=1;
            printf("\033[2J\033[H");
            menu_apres_connection();
        }
        else
        {
            printf("Ceci n'est pas une option ou incorrectement saisi,resaisissez..\n");
        }
    } while (repeter==0);
}
void manuel()
{
    char phrase[20],ecriture[18];
    int repeter=0;
    
     
    strcpy(ecriture,"Aide");
    boite(ecriture);
    strcpy(ecriture,"<- Precedent");
    boite(ecriture);
    printf("\n\n-->Saisissez votre choix:   ");
    
    do
    {
        scanf("%s",phrase);
        if(strcmp(phrase,"Aide")==0 || strcmp(phrase,"aide")==0)
        {
            repeter=1;
        }
        else if(strcmp(phrase,"precedent")==0 || strcmp(phrase,"Precedent")==0)
        {
            repeter=1;
            printf("\033[2J\033[H");
            menu_apres_connection();
        }
        else
        {
            printf("Ceci n'est pas une option ou incorrectement saisi,resaisissez..\n");
        }
    } while (repeter==0);
    
}
void type_de_partie()
{
    char phrase[20],ecriture[18];
    int repeter=0;

    printf("\033[2J\033[H");
    strcpy(ecriture,"*blitz*");
    boite(ecriture);
    strcpy(ecriture,"*rapid*");
    boite(ecriture);
    strcpy(ecriture,"*bullet*");
    boite(ecriture);
    strcpy(ecriture,"<- Precedent");
    boite(ecriture);
    printf("\n\n-->Saisissez votre choix:   ");

    do
    {
        scanf("%s",phrase);
        if(strcmp(phrase,"blitz")==0)
        {
            repeter=1;
        }
        else if(strcmp(phrase,"rapid")==0)
        {
            repeter=1;
        }
        else if(strcmp(phrase,"bullet")==0)
        {
            repeter=1;
        }
        else if(strcmp(phrase,"Precedent")==0 || strcmp(phrase,"precedent")==0)
        {
            repeter=1;
            printf("\033[2J\033[H");
            menu_apres_connection();
        }
        else
        {
            printf("Ceci n'est pas une option ou incorrectement saisi,resaisissez..\n");
        }
    } while (repeter==0);
}
void se_connecter ( )
{
  menu_apres_connection ();
}
void creer_compte ()
{
    compte compte;
    char niveau[21], nombre_char[6], *reconfirmer_char;
    bool repeter=true,choix=true,repeter2=true,repeter3=true;
    int tentative=5;
    compte.name=malloc(21*sizeof(char));
    compte.password=malloc(21*sizeof(char));
    reconfirmer_char=malloc(21*sizeof(char));
    do
    {
        compte.elo.blitz=0;
        compte.elo.rapid=0;
        compte.elo.bullet=0;
        printf("Saisissez votre pseudo :    ");
        scanf("%20s[^\n]",compte.name);
        
        getPassword(compte.password, sizeof(compte.password));
        printf("Saisissez votre motdepasse :    ");
        getPassword(compte.password, sizeof(compte.password));
        printf("ReSaisissez votre motdepasse :      ");
        getPassword(reconfirmer_char, sizeof(reconfirmer_char));
        
        if(strcmp(compte.password,reconfirmer_char)!=0)
        {
            do
            {
                printf("Cela ne correspond pas au mot de passe precedent.\n\n");
                printf("Saisissez votre motdepasse :    ");
                getPassword(compte.password, sizeof(compte.password));
                printf("ReSaisissez votre motdepasse :    ");
                getPassword(reconfirmer_char, sizeof(reconfirmer_char));
                
                if(strcmp(compte.password,reconfirmer_char)==0)
                {
                    repeter3=false;
                }
            } while (repeter3);

        }

        printf("\033[2J\033[H");
        printf("Quel est votre niveau ?\n\n");

        do
        {
            
            boite("Debutant");
            boite("Intermediaire");
            boite("Avance");
            printf("\n-->     ");
            scanf("%20s[^\n]",niveau);
            if( strcmp(niveau,"Debutant")==0 || strcmp(niveau,"debutant")==0 )
            {
                compte.elo.blitz=800;
                compte.elo.rapid=800;
                compte.elo.bullet=800;
                repeter2=false;
            }
            else if( strcmp(niveau,"Intermediaire")==0 || strcmp(niveau,"intermediaire")==0 )
            {
                compte.elo.blitz=1200;
                compte.elo.rapid=1200;
                compte.elo.bullet=1200;
                repeter2=false;
            }
            else if( strcmp(niveau,"Avance")==0 || strcmp(niveau,"avance")==0 )
            {
                compte.elo.blitz=1800;
                compte.elo.rapid=1800;
                compte.elo.bullet=1800;
                repeter2=false;
            }
            else
            {
                printf("\033[2J\033[H");
                printf("Resaisissez avec clarite votre niveau :\n");
            }
        } while (repeter2);
        sprintf(nombre_char, "%d" , compte.elo.rapid);
        printf("\033[2J\033[H");
        printf("Pseudo :\n");
        boite(compte.name);
        printf("Mot de passe :\n");
        boite(asterisk_char(compte.password));
        printf("Niveau :\n");
        boite2(niveau,nombre_char);
        choix=oui_ou_non(choix);
        
        if(choix)
        {
            printf("\033[2J\033[H");
            repeter=false;
            ajout_joueur ( compte );
            /*printf("\nVeuillez resaisir votre mot de passe pour continuer :     ");
            scanf("%20s[^\n]",reconfirmer_char);
            do
            {
                printf("\033[2J\033[H");
                if(strcmp(reconfirmer_char,compte.password)==0)
                {
                    repeter3=false;
                    ajout_joueur ( compte );
                }
                else if(tentative==1)
                {
                    tentative--;
                    printf("\nVeuillez resaisir votre mot de passe pour continuer :\n(derniere tentative)");
                    scanf("%20s[^\n]",reconfirmer_char);
                }
                else if(tentative==0)
                {
                    printf("Tentative termine\n");
                    tapez_entrer();
                    premier_menu();
                }
                else
                {
                    tentative--;
                    printf("\nVeuillez resaisir votre mot de passe pour continuer :\n(tentative %d)",tentative);
                    scanf("%20s[^\n]",reconfirmer_char);
                }
            } while (repeter3);*/
        }
        else
        {
            repeter=true;
        }
        printf("\033[2J\033[H");
    } while (repeter);
    
  menu_apres_connection ();
}
bool oui_ou_non( bool choix )
{
    char mot[6];
    bool repeter=true;
    
    do
    {
        printf("Etes-vous sur(e) de votre choix?\n\n");
        printf("        +---+---+       +---+---+\n");
        printf("        |  Oui  |       |  Non  |\n");
        printf("        +---+---+       +---+---+\n\n");
        printf("-->     ");
        scanf("%5s[^\n]",mot);
        if(strcmp(mot,"oui")==0)
        {
            repeter=false;
            choix=true;
        }
        else if(strcmp(mot,"non")==0)
        {
            repeter=false;
            choix=false;
        }
        else
        {
            printf("\nNe saisissez que 'oui' ou 'non'.\n\n");
        }
    } while (repeter);
    
    return choix;
}
void tapez_entrer()
{
    char *pas_important;
    pas_important=malloc(2*sizeof(char));
    printf("Entrer n'importe quel touche:\n");
    scanf("%1s[^\n]",pas_important);
    printf("\033[2J\033[H");
}
