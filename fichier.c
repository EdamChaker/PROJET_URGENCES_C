#include <stdio.h>
#include <string.h>
#include <time.h>
#include "fichier.h"

#include "admission.h"
#include "gestion_files.h"
#include "consultation.h"
#include "statistiques.h"


#include "affichage.h"

void ecrire_patient(FILE *f, Patient p) {
    fprintf(f, "%d;%s;%d;%d;%s;%ld;%ld;%d\n",
            p.id, p.nom, p.age, p.gravite, p.motif,
            p.ta, p.ts, p.tat);
}

void copier_champ(char ch[], int N, const char *CH) {
    strncpy(ch, CH, N - 1);
    ch[N - 1] = '\0';
}

int lire_patient(char ligne_txt[], Patient *p) {
    long ta, ts;
    enlever_retour_ligne(ligne_txt);
    if (ligne_txt[0] == '\0' || ligne_txt[0] == '#') return 0;

    if (sscanf(ligne_txt, "%d;%29[^;];%d;%d;%49[^;];%ld;%ld;%d",
               &p->id, p->nom, &p->age, &p->gravite, p->motif,
               &ta, &ts, &p->tat) != 8) {
        return 0;
    }
    p->ta = (time_t)ta;
    p->ts = (time_t)ts;
    return 1;
}

void afficher__ligne_patient(Patient p) {
    char h_ta[16], h_ts[16];
    formater_heure(p.ta, h_ta);
    formater_heure(p.ts, h_ts);
    printf("  ID:%03d | %-15s | %3d ans | S%d | Ta:%s -> Ts:%s | Tat:%3ds | %s\n",
           p.id, p.nom, p.age, p.gravite, h_ta, h_ts, p.tat, p.motif);
}

void sauvegarder_patients(Liste tete, char nom_fichier[]) {
    FILE *f = fopen(nom_fichier, "w");
    Liste courant = tete;

    if (!f) {
        printf("  %sErreur d'ouverture de '%s'.%s\n",C_ROUGE, nom_fichier,C_RESET);
        return;
    }

    while (courant) {
        ecrire_patient(f, courant->val);
        courant = courant->suiv;
    }

    fclose(f);
    printf("  %sPatients sauvegardes dans '%s'.%s\n", C_VERT, nom_fichier, C_RESET);
}

Liste charger_patients(char nom_fichier[], Arbre *racine, File files[]) {
    FILE *f = fopen(nom_fichier, "r");
    Liste tete = NULL;
    Patient p;
    char ligne_txt[200];
    time_t maintenant = time(NULL);

    if (!f) {
        return NULL;
    }

    while (fgets(ligne_txt, sizeof(ligne_txt), f)) {
        if (!lire_patient(ligne_txt, &p)) {
            continue;
        }
        if (p.ta == 0) {
            p.ta = maintenant;
        }
        p.ta_salle = p.ta;

        tete = ajouter_liste(tete, p);
        *racine = inserer_arbre(*racine, p);
        if (p.ts == 0) {
            ajouter_dans_file_gravite(files, p);
        }
    }

    fclose(f);
    return tete;
}

void sauvegarder_historique(Pile *p_pile, char nom_fichier[]) {
    FILE *f;
    Patient p;
    int nb = 0;

    if (est_pile_vide(*p_pile)) {
        printf("  Aucune sortie.\n");
        return;
    }

    f = fopen(nom_fichier, "a");
    if (!f) {
        printf("  %sErreur d'ouverture de '%s'.%s\n",C_ROUGE, nom_fichier,C_RESET);
        return;
    }

    while (depiler(p_pile, &p)) {
        ecrire_patient(f, p);
        nb++;
    }

    fclose(f);
    printf("  %s%d sortie(s) archivee(s) dans '%s'.%s\n", C_VERT, nb, nom_fichier, C_RESET);
}

void afficher_historique_permanent(char nom_fichier[]) {
    FILE *f = fopen(nom_fichier, "r");
    char ligne_txt[200];
    Patient p;
    int vide = 1;

    if (!f) {
        printf("  %sErreur d'ouverture de '%s'.%s\n",C_ROUGE, nom_fichier,C_RESET);
        return;
    }

    while (fgets(ligne_txt, sizeof(ligne_txt), f)) {
        if (lire_patient(ligne_txt, &p)) {
            afficher__ligne_patient(p);
            vide = 0;
        }
    }

    if (vide) {
        printf("  Historique permanent vide.\n");
    }
    fclose(f);
}