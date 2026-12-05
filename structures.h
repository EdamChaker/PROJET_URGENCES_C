#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <time.h>

typedef struct Patient {
    int id;
    char nom[30];
    int age;
    int gravite;
    char motif[50];
    time_t ta;
    time_t ts;
    int tat;
    time_t ta_salle;
} Patient;
/*-----------------------------------------------------------------------------------------------*/
typedef struct NoeudListe {
    Patient val;
    struct NoeudListe *suiv;
}NoeudListe;
typedef NoeudListe* Liste;

Liste ajouter_liste(Liste tete, Patient p);
void maj_patient_liste(Liste tete, Patient p);
void afficher_liste(Liste tete);
void liberer_liste(Liste tete);
/*-----------------------------------------------------------------------------------------------*/
typedef struct NoeudFile {
    Patient val;
    struct NoeudFile *suivant;
}NoeudFile;

typedef struct {
    NoeudFile *tete;
    NoeudFile *queue;
} File;

int est_file_vide(File f);
void init_file(File *f);
void enfiler(File *f, Patient p);
int defiler(File *f, Patient *p);
int compter_file(File f);
void afficher_file(File f);
void liberer_file(File *f);
/*-----------------------------------------------------------------------------------------------*/
typedef struct NoeudPile {
    Patient val;
    struct NoeudPile *suivant;
}NoeudPile;

typedef struct {
    NoeudPile *sommet;
} Pile;

int est_pile_vide(Pile p);
void init_pile(Pile *p);
void empiler(Pile *p, Patient val);
int depiler(Pile *p, Patient *val);
int compter_pile(Pile p);
void afficher_pile(Pile p);
void liberer_pile(Pile *p);
/*-----------------------------------------------------------------------------------------------*/
typedef struct NoeudArbre {
    Patient val;
    struct NoeudArbre *gauche;
    struct NoeudArbre *droite;
}NoeudArbre;
typedef NoeudArbre* Arbre;

Arbre inserer_arbre(Arbre racine, Patient p);
Arbre rechercher_arbre(Arbre racine, int id);
void maj_patient_arbre(Arbre racine, Patient p);
void liberer_arbre(Arbre racine);

#endif