
#ifndef AUTRE
  #define AUTRE

  void titre();
  void boite(char *ecriture);
  void boite2(char *ecriture,char *ecriture2);
  char* asterisk_char( char *ecriture );
  void getPassword(char *buffer, int size);
  
  void premier_menu ();
  void menu_apres_connection ();
  
  void type_de_partie();
  void manuel();
  void jouer();
  
  void creer_compte();
  void se_connecter();
  
  bool oui_ou_non( bool choix );
  void tapez_entrer();
#endif
