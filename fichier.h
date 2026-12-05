#ifndef FICHIER_H
#define FICHIER_H

#include "structures.h"

void sauvegarder_patients(Liste tete, char nom_fichier[]);
Liste charger_patients(char nom_fichier[], Arbre *racine, File files[]);
void sauvegarder_historique(Pile *p_pile, char nom_fichier[]);
void afficher_historique_permanent(char nom_fichier[]);

#endif
