#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <time.h>


#define C_RESET "\033[0m"
#define C_CYAN  "\033[36m"
#define C_ROUGE "\033[31m"
#define C_JAUNE "\033[33m"
#define C_VERT  "\033[32m"
#define C_BLANC "\033[37m"
#define C_GRAS  "\033[1m"
#define C_VIOLET  "\033[35m"



#define LARGEUR_CADRE 68

void separateur(void);
void ligne(const char *couleur, const char *texte);
void titre_section(const char *titre);
void formater_heure(time_t t, char SALLES[]);
void vider_clavier(void);
void enlever_retour_ligne(char chaine[]);
void afficher_menu(void);

#endif
