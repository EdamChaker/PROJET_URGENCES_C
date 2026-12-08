#include <stdio.h>
#include <time.h>
#include "consultation.h"
#include "affichage.h"

void synchroniser_patient(Liste liste, Arbre racine, Patient p) {
    maj_patient_liste(liste, p); /*maj : metre a jour*/
    maj_patient_arbre(racine, p);
}

void init_SALLE(SALLE tab_SALLE[]) { /*init: intialiser*/
    int i;
    for (i = 0; i < NB_SALLES; i++) {
        tab_SALLE[i].numero = i + 1;
        tab_SALLE[i].occupe = 0;
        tab_SALLE[i].nb_consultations = 0;
    }
}

void afficher_SALLE(SALLE tab_SALLE[]) {
    int i;
    for (i = 0; i < NB_SALLES; i++) {
        if (tab_SALLE[i].occupe) {
            printf("%s|%s  Salle %d : OCCUPEE | ID:%03d - %-12.12s (G%d) | %-16.16s %s|%s\n",
                   C_CYAN,C_GRAS C_JAUNE, tab_SALLE[i].numero, tab_SALLE[i].patient.id,
                   tab_SALLE[i].patient.nom, tab_SALLE[i].patient.gravite,
                   tab_SALLE[i].patient.motif, C_CYAN, C_RESET);
        } else {
            printf("%s|%s  Salle %d : LIBRE   | Consultations effectuees : %-19d%s|%s\n",
                   C_CYAN,C_GRAS C_VERT, tab_SALLE[i].numero,
                   tab_SALLE[i].nb_consultations, C_CYAN, C_RESET);
        }
    }
}

void prendre_en_charge(File files[], SALLE tab_SALLE[], Liste liste, Arbre racine) {
    int i, SALLE_libre = -1;
    Patient p;
    for (i = 0; i < NB_SALLES; i++) {
        if (!tab_SALLE[i].occupe) {
            SALLE_libre = i;
            break;
        }
    }
    if (SALLE_libre == -1) {
        printf("  %sToutes les salles (%d/%d) sont occupees !%s\n",
               C_ROUGE, NB_SALLES, NB_SALLES, C_RESET);
        return;
    }
    if (!defiler(&files[0], &p)) {
        printf("  %sAucun patient en salle d'attente 1.%s\n", C_JAUNE, C_RESET);
        return;
    }
    p.tat = (int)difftime(time(NULL), p.ta);
    synchroniser_patient(liste, racine, p);

    tab_SALLE[SALLE_libre].occupe = 1;
    tab_SALLE[SALLE_libre].nb_consultations++;
    tab_SALLE[SALLE_libre].patient = p;

    printf("  %sPatient %03d (%s - Gravite %d) installe en Salle %d (Tat = %d s).%s\n",
           C_VERT, p.id, p.nom, p.gravite, SALLE_libre + 1, p.tat, C_RESET);
}
void terminer_soin(SALLE tab_SALLE[], Pile *historique, Liste liste, Arbre racine) {
    int num = 0;
    Patient p;
    char h_ts[16];

    separateur();
    afficher_SALLE(tab_SALLE);
    separateur();

    printf("  %sNumero de la salle a liberer (1 a %d) : %s", C_GRAS, NB_SALLES, C_RESET);
    if (scanf("%d", &num) != 1) {
        num = 0;
    }
    vider_clavier();

    if (num < 1 || num > NB_SALLES || !tab_SALLE[num - 1].occupe) {
        printf("  %sSalle invalide ou deja libre.%s\n", C_ROUGE, C_RESET);
        return;
    }

    p = tab_SALLE[num - 1].patient;
    p.ts = time(NULL);

    synchroniser_patient(liste, racine, p);
    empiler(historique, p);
    tab_SALLE[num - 1].occupe = 0;

    formater_heure(p.ts, h_ts);
    printf("  %sSortie validee : %s (ID %03d) a %s.%s\n",
           C_GRAS C_VERT, p.nom, p.id, h_ts, C_RESET);
}
