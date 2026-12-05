#ifndef CONSULTATION_H
#define CONSULTATION_H

#include "structures.h"

#define NB_SALLES 3 

typedef struct SALLE {
    int numero;
    int occupe;
    int nb_consultations;
    Patient patient;
} SALLE;

void init_SALLE(SALLE tab_SALLE[]);
void afficher_SALLE(SALLE tab_SALLE[]);
void prendre_en_charge(File files[], SALLE tab_SALLE[], Liste liste, Arbre racine);
void terminer_soin(SALLE tab_SALLE[], Pile *historique, Liste liste, Arbre racine);

#endif
