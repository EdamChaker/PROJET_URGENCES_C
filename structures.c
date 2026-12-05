#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "affichage.h"

void afficher_ligne_patient(const char *prefixe, Patient p, int avec_ts) {
    char h_ta[16], h_ts[16];
    formater_heure(p.ta, h_ta);
    if (avec_ts) {
        formater_heure(p.ts, h_ts);
        printf("%sID:%03d | %-15s | %3d ans | G%d | Ta:%s -> Ts:%s | Tat:%3ds | %s\n",
               prefixe, p.id, p.nom, p.age, p.gravite, h_ta, h_ts, p.tat, p.motif);
    } else {
        printf("%sID:%03d | %-15s | %3d ans | Ta:%s | Tat:%3ds | %s\n",
               prefixe, p.id, p.nom, p.age, h_ta, p.tat, p.motif);
    }
}

Liste ajouter_liste(Liste tete, Patient p) {
    Liste nouveau = malloc(sizeof(NoeudListe));
    if (!nouveau) {
        printf("Erreur : allocation memoire impossible !\n");
        return tete;
    }
    nouveau->val = p;
    nouveau->suiv = tete;
    return nouveau;
}

void maj_patient_liste(Liste tete, Patient p) {
    while (tete != NULL) {
        if (tete->val.id == p.id) {
            tete->val = p;
            return;
        }
        tete = tete->suiv;
    }
}
/*-----------------------------------------------------------------------------------------------*/
void afficher_liste(Liste tete) {
    if (tete == NULL) {
        printf("  %sAucun patient enregistre.\n%s", C_GRAS, C_RESET);
        return;
    }
    while (tete != NULL) {
        afficher_ligne_patient("  ", tete->val, 1);
        tete = tete->suiv;
    }
}

void liberer_liste(Liste tete) {
    while (tete != NULL) {
        Liste temp = tete;
        tete = tete->suiv;
        free(temp);
    }
}
/*-----------------------------------------------------------------------------------------------*/
int est_file_vide(File f) {
    return (f.tete == NULL && f.queue == NULL);
}

void init_file(File *f) {
    if (f != NULL) {
        f->tete = NULL;
        f->queue = NULL;
    }
}

void enfiler(File *f, Patient p) {
    NoeudFile *aux;
    if (f == NULL) return;
    aux = malloc(sizeof(NoeudFile));
    if (!aux) {
        printf("%sErreur : allocation memoire impossible !%s\n", C_ROUGE, C_RESET);
        return;
    }
    aux->val = p;
    aux->suivant = NULL;
    if (est_file_vide(*f)) f->tete = aux;
    else f->queue->suivant = aux;
    f->queue = aux;
}

int defiler(File *f, Patient *p) {
    NoeudFile *aux;
    if (f == NULL || est_file_vide(*f)) return 0;
    aux = f->tete;
    if (p != NULL) *p = aux->val;
    f->tete = aux->suivant;
    if (f->tete == NULL) f->queue = NULL;
    free(aux);
    return 1;
}

int compter_file(File f) {
    int nb = 0;
    while (f.tete != NULL) {
        nb++;
        f.tete = f.tete->suivant;
    }
    return nb;
}

void afficher_file(File f) {
    if (est_file_vide(f)) {
        printf("    %s(Salle vide)\n%s", C_GRAS, C_RESET);
        return;
    }
    while (f.tete != NULL) {
        afficher_ligne_patient("    ", f.tete->val, 0);
        f.tete = f.tete->suivant;
    }
}

void liberer_file(File *f) {
    Patient p;
    while (f != NULL && defiler(f, &p)) {}
}
/*-----------------------------------------------------------------------------------------------*/
int est_pile_vide(Pile p) {
    return (p.sommet == NULL);
}

void init_pile(Pile *p) {
    if (p != NULL) p->sommet = NULL;
}

void empiler(Pile *p, Patient val) {
    NoeudPile *aux;
    if (p == NULL) return;
    aux = malloc(sizeof(NoeudPile));
    if (!aux) {
        printf("Erreur : allocation memoire impossible !\n");
        return;
    }
    aux->val = val;
    aux->suivant = p->sommet;
    p->sommet = aux;
}

int depiler(Pile *p, Patient *val) {
    NoeudPile *aux;
    if (p == NULL || est_pile_vide(*p)) return 0;
    aux = p->sommet;
    if (val != NULL) *val = aux->val;
    p->sommet = aux->suivant;
    free(aux);
    return 1;
}

int compter_pile(Pile p) {
    int nb = 0;
    while (p.sommet != NULL) {
        nb++;
        p.sommet = p.sommet->suivant;
    }
    return nb;
}

void afficher_pile(Pile p) {
    if (est_pile_vide(p)) {
        printf("  %sHistorique temporaire vide .\n%s", C_GRAS, C_RESET);
        return;
    }
    while (p.sommet != NULL) {
        afficher_ligne_patient("  ", p.sommet->val, 1);
        p.sommet = p.sommet->suivant;
    }
}

void liberer_pile(Pile *p) {
    Patient val;
    while (p != NULL && depiler(p, &val)) {}
}
/*-----------------------------------------------------------------------------------------------*/
Arbre inserer_arbre(Arbre racine, Patient p) {
    if (racine == NULL) {
        Arbre nouveau = malloc(sizeof(NoeudArbre));
        if (nouveau != NULL) {
            nouveau->val = p;
            nouveau->gauche = NULL;
            nouveau->droite = NULL;
        }
        return nouveau;
    }
    if (p.id < racine->val.id) racine->gauche = inserer_arbre(racine->gauche, p);
    else if (p.id > racine->val.id) racine->droite = inserer_arbre(racine->droite, p);
    return racine;
}

Arbre rechercher_arbre(Arbre racine, int id) {
    while (racine != NULL && racine->val.id != id) {
        racine = (id < racine->val.id) ? racine->gauche : racine->droite;
    }
    return racine;
}

void maj_patient_arbre(Arbre racine, Patient p) {
    Arbre noeud = rechercher_arbre(racine, p.id);
    if (noeud != NULL) noeud->val = p;
}

void liberer_arbre(Arbre racine) {
    if (racine == NULL) return;
    liberer_arbre(racine->gauche);
    liberer_arbre(racine->droite);
    free(racine);
}