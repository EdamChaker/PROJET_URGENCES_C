#include <stdio.h>
#include <time.h>
#include "gestion_files.h"
#include "affichage.h"

void actualiser_patient(Patient *p, time_t maintenant, Liste liste, Arbre racine) {
    p->tat = (int)difftime(maintenant, p->ta);
    maj_patient_liste(liste, *p);
    maj_patient_arbre(racine, *p);
}

void ajouter_dans_file_gravite(File files[], Patient p) {
    int idx = p.gravite - 1;
    int nb_actuel;

    if (idx < 0 || idx >= NB_FILES) {
        idx = NB_FILES - 1;
    }

    nb_actuel = compter_file(files[idx]);
    if (nb_actuel >= CAPACITE_FILE) {
        printf("  %s[ALERTE]%s Salle d'attente %d (S%d) saturee (%d/%d) !!\n",
              C_GRAS C_JAUNE, C_RESET, idx + 1, idx + 1, nb_actuel, CAPACITE_FILE);
    }

    enfiler(&files[idx], p);
}

int escalader_file(File *source, File *destination, int nouvelle_gravite,
                          int seuil, time_t maintenant, Liste liste, Arbre racine) {
    File reste;
    Patient p;
    int nb = 0;

    if (!source || !destination) {
        return 0;
    }

    init_file(&reste);
    while (defiler(source, &p)) {
        if (difftime(maintenant, p.ta_salle) >= seuil) {
            p.gravite = nouvelle_gravite;
            p.ta_salle = maintenant;
            enfiler(destination, p);
            printf("  %s[ESCALADE]%s Patient %03d (%s) -> File %d (Gravite %d)!!\n",
                  C_GRAS C_ROUGE, C_RESET, p.id, p.nom, nouvelle_gravite, nouvelle_gravite);
            nb++;
        } else {
            enfiler(&reste, p);
        }
        actualiser_patient(&p, maintenant, liste, racine);
    }

    *source = reste;
    return nb;
}

int verifier_escalade(File files[], Liste liste, Arbre racine) {
    time_t maintenant = time(NULL);
    File reste_f1;
    Patient p;
    int nb_totale_escalades = 0;

    init_file(&reste_f1);
    while (defiler(&files[0], &p)) {
        actualiser_patient(&p, maintenant, liste, racine);
        enfiler(&reste_f1, p);
    }
    files[0] = reste_f1;

    nb_totale_escalades += escalader_file(&files[1], &files[0], 1, SEUIL_2_VERS_1,
                                  maintenant, liste, racine);
    nb_totale_escalades += escalader_file(&files[2], &files[1], 2, SEUIL_3_VERS_2,
                                  maintenant, liste, racine);

    return nb_totale_escalades;
}

void afficher_toutes_files(File files[]) {
    char *T[NB_FILES] = {
        "        ===[SALLE D'ATTENTE] 1 -- GRAVITE 1 (URGENT)",
        "        ===[SALLE D'ATTENTE] 2 -- GRAVITE 2 (MOYEN) ",
        "        ===[SALLE D'ATTENTE] 3 -- GRAVITE 3 (FAIBLE)"
    };
    char *couleurs[NB_FILES] = { C_ROUGE, C_JAUNE, C_VERT};
    int i;

    for (i = 0; i < NB_FILES; i++) {
        printf("\n  %s %s [%d patient(s)] ===%s\n",couleurs[i], T[i], compter_file(files[i]), C_RESET);
        afficher_file(files[i]);
    }
}