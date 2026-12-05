#include <stdio.h>
#include <string.h>
#include "affichage.h"

void separateur(void) {
    printf("%s#====================================================================#%s\n",
           C_CYAN, C_RESET);
}

void ligne(const char *couleur, const char *texte) {
    printf("%s|%s%-*.*s%s%s|%s%s\n",
           C_CYAN, couleur, LARGEUR_CADRE, LARGEUR_CADRE, texte, C_RESET,C_CYAN,C_CYAN,C_RESET);
}

void titre_section(const char *titre) {
    printf("\n");
    separateur();
    ligne(C_GRAS C_CYAN, titre);
    separateur();
}

void formater_heure(time_t t, char ch[]) {
    if (t == 0) {
        strcpy(ch, "--:--:--");
        return;
    }
    strftime(ch, 16, "%H:%M:%S", localtime(&t));
}

void vider_clavier(void) {
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

void enlever_retour_ligne(char chaine[]) {
    int i = 0;
    while (chaine[i] != '\0') {
        if (chaine[i] == '\n') {
            chaine[i] = '\0';
            break;
        }
        i++;
    }
}

void afficher_menu() {
    char *options[] = {
        "   [1]  Saisir un nouveau patient ",
        "   [2]  Afficher les 3 salles d'attente (S1 / S2 / S3)",
        "   [3]  Appeler patient de la salle d'attente 1 en consultation",
        "   [4]  Terminer une consultation ",
        "   [5]  Tableau de bord du service ",
        "   [6]  Rechercher un patient par ID ",
        "   [7]  Afficher tous les patients ",
        "   [8]  Historique ",
        "   [9]  Statistiques du service",
        "   [10] Sauvegarder ",
        "   [0]  Quitter"
    };
    char *couleurs[] = {
        C_BLANC, C_JAUNE, C_VERT,  C_BLANC, C_CYAN,
        C_BLANC, C_JAUNE, C_BLANC, C_CYAN, C_VERT, C_ROUGE
    };
    char heure[16];
    int i, nb = 11;

    formater_heure(time(NULL), heure);
    printf("\n");
    separateur();
    printf("%s|%s   URGENCES HOSPITALIERES  -  ENSI  -  Heure : %-21s%s%s|%s\n",
           C_CYAN, C_GRAS C_VIOLET, heure, C_RESET,C_CYAN,C_RESET);
    separateur();

    for (i = 0; i < nb; i++) {
        ligne(couleurs[i], options[i]);
    }

    separateur();
    printf("%sVotre choix : %s", C_GRAS, C_RESET);
}