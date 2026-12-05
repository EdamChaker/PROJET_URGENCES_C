#ifndef GESTION_FILES_H
#define GESTION_FILES_H

#include "structures.h"

#define NB_FILES        3   
#define CAPACITE_FILE   10   
#define SEUIL_2_VERS_1  520  
#define SEUIL_3_VERS_2  600  

void ajouter_dans_file_gravite(File files[], Patient p);
int verifier_escalade(File files[], Liste liste, Arbre racine);
void afficher_toutes_files(File files[]);

#endif
