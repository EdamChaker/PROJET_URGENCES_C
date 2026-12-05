#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "admission.h"
#include "affichage.h"

void lire_texte(const char *msg, char ch[], int taille) {
    do {
        printf("  %s : ", msg);
        if (fgets(ch, taille, stdin) == NULL) {
            ch[0] = '\0';
            continue;
        }
        enlever_retour_ligne(ch);
    } while (ch[0] == '\0');
}

int lire_entier(const char *msg, int min, int max) {
    int val;
    do {
        printf("  %s (de %d a %d) : ", msg, min, max);
        if (scanf("%d", &val) != 1) {
            val = min - 1;
        }
        vider_clavier();
    } while (val < min || val > max);
    return val;
}

int generer_id_unique(Arbre racine) {
    int id;
    do {
        id = (rand() % 999) + 1;
    } while (rechercher_arbre(racine, id) != NULL);
    return id;
}

Patient saisir_patient(Arbre racine) {
    Patient p;
    p.id = generer_id_unique(racine);
    printf("  ID unique attribue : %s%03d%s\n", C_CYAN, p.id, C_RESET);
    lire_texte("Nom du patient", p.nom, sizeof(p.nom));
    p.age = lire_entier("Age", 0, 120);
    p.gravite = lire_entier("Gravite (1=Urgent, 2=Moyen, 3=Faible)", 1, 3);
    lire_texte("Motif", p.motif, sizeof(p.motif));
    p.ta = time(NULL);
    p.ts = 0;
    p.tat = 0;
    p.ta_salle = p.ta;
    return p;
}