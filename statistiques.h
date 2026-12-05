#ifndef STATISTIQUES_H
#define STATISTIQUES_H

#include "structures.h"
#include "consultation.h"
#include "gestion_files.h"

void afficher_tableau_de_bord(File files[], SALLE tab_SALLE[], Liste liste,
                              Pile historique, int total_escalades);
void afficher_statistiques(Liste liste, File files[], SALLE tab_SALLE[]);

#endif
