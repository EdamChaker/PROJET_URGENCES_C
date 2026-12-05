#include <stdio.h>
#include "statistiques.h"
#include "affichage.h"

char *NOMS_NIVEAUX[NB_FILES] = {
    "Urgent",
    "Moyen ",
    "Faible"
};
char *COULEURS_NIVEAUX[NB_FILES] = { C_ROUGE, C_JAUNE, C_VERT};

int compter_salles_occupees(SALLE tab_salle[]) {
    int i, occ = 0;
    for (i = 0; i < NB_SALLES; i++) {
        if (tab_salle[i].occupe) {
            occ++;
        }
    }
    return occ;
}

void analyser_liste(Liste liste, int *total, int *sortis,
                    long *somme_age, long *somme_tat, int nb_grav[]) {
    Liste c = liste;
    *total = 0;
    *sortis = 0;
    *somme_age = 0;
    *somme_tat = 0;
    nb_grav[0] = nb_grav[1] = nb_grav[2] = 0;

    while (c != NULL) {
        int g = c->val.gravite;
        (*total)++;
        *somme_age += c->val.age;
        *somme_tat += c->val.tat;
        if (c->val.ts != 0) {
            (*sortis)++;
        }
        if (g >= 1 && g <= NB_FILES) {
            nb_grav[g - 1]++;
        } else {
            nb_grav[NB_FILES - 1]++;
        }
        c = c->suiv;
    }
}

void afficher_tableau_de_bord(File files[], SALLE tab_salle[], Liste liste,
                              Pile historique, int total_escalades) {
    int nb_total, nb_sortis, nb_grav[3];
    long somme_age, somme_tat;
    int nb_attente = 0;
    int nb_salle_occ = compter_salles_occupees(tab_salle);
    int nb_par_file[NB_FILES];
    int i;

    analyser_liste(liste, &nb_total, &nb_sortis, &somme_age, &somme_tat, nb_grav);
    for (i = 0; i < NB_FILES; i++) {
        nb_par_file[i] = compter_file(files[i]);
        nb_attente += nb_par_file[i];
    }

    titre_section("   TABLEAU DE BORD  -  ETAT EN TEMPS REEL DU SERVICE");

    printf("%s|%s  Patients total:%-3d | En attente:%-3d | En salle:%d/%d | Sortis:%-3d     %s|%s\n",
           C_CYAN, C_BLANC, nb_total, nb_attente, nb_salle_occ, NB_SALLES, nb_sortis,
           C_CYAN, C_RESET);

    printf("%s|%s  Escalades effectuees : %-3d%40s%s|%s\n",
       C_CYAN, C_ROUGE, total_escalades, "", C_CYAN, C_RESET);
    separateur();

    ligne(C_GRAS C_CYAN, "  [SALLES DE CONSULTATION]");
    afficher_SALLE(tab_salle);
    separateur();

    ligne(C_GRAS C_CYAN, "  [SALLES D'ATTENTE - ENTREE EN SALLE : SALLE 1 UNIQUEMENT]");
    for (i = 0; i < NB_FILES; i++) {
        if (files[i].tete != NULL) {
            printf("%s|%s  SALLE %d (%s) : %2d | Prochain: %03d %-14.14s (Tat:%4ds)    %s|%s\n",
                   C_CYAN, COULEURS_NIVEAUX[i], i + 1, NOMS_NIVEAUX[i], nb_par_file[i],
                   files[i].tete->val.id, files[i].tete->val.nom, files[i].tete->val.tat,
                   C_CYAN, C_RESET);
        } else {
            printf("%s|%s  SALLE %d (%s) :  0 | Aucun patient                                %s|%s\n",
                   C_CYAN, COULEURS_NIVEAUX[i], i + 1, NOMS_NIVEAUX[i], C_CYAN, C_RESET);
        }
    }
    separateur();
}

void afficher_statistiques(Liste liste, File files[], SALLE tab_salle[]) {
    int total, nb_sortis, nb_grav[3];
    long somme_age, somme_tat;
    int salle_occ = compter_salles_occupees(tab_salle);
    int i;
    double tat_moy;

    analyser_liste(liste, &total, &nb_sortis, &somme_age, &somme_tat, nb_grav);

    titre_section("   STATISTIQUES DU SERVICE DES URGENCES");

    if (total == 0) {
        ligne(C_JAUNE, "  Aucune donnee disponible.");
        separateur();
        return;
    }

    printf("%s|%s  Nombre total de patients enregistres : %-4d (Sortis : %-4d)       %s|%s\n",
           C_CYAN, C_BLANC, total, nb_sortis, C_CYAN, C_RESET);

    for (i = 0; i < NB_FILES; i++) {
        printf("%s|%s  Gravite %d (%s) : %-4d (%5.1f%%)                                  %s  |%s\n",
               C_CYAN, COULEURS_NIVEAUX[i], i + 1, NOMS_NIVEAUX[i],
               nb_grav[i], (100.0 * nb_grav[i]) / total, C_CYAN, C_RESET);
    }
    separateur();

    for (i = 0; i < NB_FILES; i++) {
        int nb_f = compter_file(files[i]);
        double taux = (100.0 * nb_f) / CAPACITE_FILE;
        printf("%s|%s  Taux occupation Salle d'attente %d (G%d) : %2d/%-2d (%5.1f%%)           %s|%s\n",
               C_CYAN, C_BLANC, i + 1, i + 1, nb_f, CAPACITE_FILE, taux, C_CYAN, C_RESET);
    }

    printf("%s|%s  Taux occupation Salles consultation   : %2d/%-2d (%5.1f%%)            %s|%s\n",
           C_CYAN, C_BLANC, salle_occ, NB_SALLES, (100.0 * salle_occ) / NB_SALLES, C_CYAN, C_RESET);
    separateur();

    tat_moy = (double)somme_tat / total;
    printf("%s|%s  Temps d'attente moyen (Tat) : %6.1f sec (%5.2f min)              %s|%s\n",
           C_CYAN, C_BLANC, tat_moy, tat_moy / 60.0, C_CYAN, C_RESET);

    printf("%s|%s  Age moyen des patients      : %5.1f ans                           %s|%s\n",
           C_CYAN, C_BLANC, (double)somme_age / total, C_CYAN, C_RESET);
    separateur();
}