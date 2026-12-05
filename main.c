#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "structures.h"
#include "fichier.h"
#include "affichage.h"
#include "admission.h"
#include "gestion_files.h"
#include "consultation.h"
#include "statistiques.h"



int lire_entier_menu(char *ch) {
    int val;
    if (ch != NULL) {
        printf("%s", ch);
    }
    if (scanf("%d", &val) != 1) {
        val = -1;
    }
    vider_clavier();
    return val;
}


void ajouter_patient(Liste *liste, Arbre *racine, File files[]) {
    Patient p = saisir_patient(*racine);
    if (p.id == -1) {
        return;
    }
    *liste = ajouter_liste(*liste, p);
    *racine = inserer_arbre(*racine, p);
    ajouter_dans_file_gravite(files, p);
    printf("  %sPatient %s (ID %03d) ajoute en File %d.%s\n",
           C_VERT, p.nom, p.id, p.gravite, C_RESET);
}


void rechercher_patient_menu(Arbre racine) {
    int id_rech = lire_entier_menu("  Entrez l'ID a rechercher (1 a 999) : ");
    Arbre res = rechercher_arbre(racine, id_rech);
    char h_ta[16], h_ts[16];

    if (res == NULL) {
        printf("  %sPatient ID %03d introuvable.%s\n",
               C_ROUGE, id_rech, C_RESET);
        return;
    }

    formater_heure(res->val.ta, h_ta);
    formater_heure(res->val.ts, h_ts);
    printf("  %sTrouve :%s ID:%03d | %s (%d ans) | Gravite:%d\n",
           C_VERT, C_RESET, res->val.id, res->val.nom,
           res->val.age, res->val.gravite);
    printf("  Motif : %s | Ta:%s | Ts:%s | Tat:%ds\n",
           res->val.motif, h_ta, h_ts, res->val.tat);
}


void tout_liberer(Liste liste, Arbre racine, Pile *pile, File files[]) {
    int i;
    liberer_liste(liste);
    liberer_arbre(racine);
    liberer_pile(pile);
    for (i = 0; i < NB_FILES; i++) {
        liberer_file(&files[i]);
    }
}

int main(void) {
    File files[NB_FILES];
    Pile pile_historique;
    Arbre arbre_patients = NULL;
    SALLE tab_SALLE[NB_SALLES];

    int choix = -1;
    int total_escalades = 0;
    int i;

    srand((unsigned int)time(NULL));
    for (i = 0; i < NB_FILES; i++) {
        init_file(&files[i]);
    }
    init_pile(&pile_historique);
    init_SALLE(tab_SALLE);

    Liste liste_patients = charger_patients("patients.txt", &arbre_patients, files);

    while (choix != 0) {
        total_escalades += verifier_escalade(files, liste_patients, arbre_patients);
        afficher_menu();
        choix = lire_entier_menu(NULL);
        total_escalades += verifier_escalade(files, liste_patients, arbre_patients);

        switch (choix) {
            case 1:
                titre_section("   NOUVEAU PATIENT");
                ajouter_patient(&liste_patients, &arbre_patients, files);
                break;

            case 2:
                titre_section("   ETAT DES 3 SALLES D'ATTENTE");
                afficher_toutes_files(files);
                break;

            case 3:
                titre_section("   APPEL EN SALLE DE CONSULTATION (SALLE 1)");
                prendre_en_charge(files, tab_SALLE, liste_patients, arbre_patients);
                break;

            case 4:
                titre_section("   FIN DE CONSULTATION ");
                terminer_soin(tab_SALLE, &pile_historique, liste_patients, arbre_patients);
                break;

            case 5:
                afficher_tableau_de_bord(files, tab_SALLE, liste_patients,
                                         pile_historique, total_escalades);
                break;

            case 6:
                titre_section("   RECHERCHE D'UN PATIENT PAR ID ");
                rechercher_patient_menu(arbre_patients);
                break;

            case 7:
                titre_section("   LISTE DES PATIENTS ");
                afficher_liste(liste_patients);
                break;

            case 8:
                titre_section("   HISTORIQUE DES SORTIES");
                printf("  %s--- 1. Historique temporaire  ---%s\n",
                       C_GRAS C_JAUNE, C_RESET);
                afficher_pile(pile_historique);
                printf("\n  %s--- 2. Historique permanent  ---%s\n",
                       C_GRAS C_VERT, C_RESET);
                afficher_historique_permanent("historique.txt");
                break;

            case 9:
                afficher_statistiques(liste_patients, files, tab_SALLE);
                break;

            case 10:
                titre_section("   SAUVEGARDE DES DONNEES");
                sauvegarder_patients(liste_patients, "patients.txt");
                sauvegarder_historique(&pile_historique, "historique.txt");
                break;

            case 0:
                if (!est_pile_vide(pile_historique)) {
                    printf("\n  %s[ATTENTION] Historique temporaire non sauvegarde -> efface a la fermeture.%s\n",
                           C_ROUGE, C_RESET);
                }
                printf("  %sFermeture du service des urgences. ! ! BYE ! ! %s\n",C_GRAS C_VERT,C_RESET);
                break;

            default:
                printf("  %sChoix invalide.%s !! \n", C_GRAS C_ROUGE, C_RESET);
                break;
        }
    }

    tout_liberer(liste_patients, arbre_patients, &pile_historique, files);
    return 0;
}