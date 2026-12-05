# Systeme de Gestion des Urgences Hospitalieres (ENSI)

Application console en C pour la gestion d'un service d'urgences hospitalieres : admission des patients avec generation d'identifiant unique, gestion de 3 salles d'attente par niveau de gravite, 3 salles de consultation, escalade automatique selon le temps d'attente, tableau de bord en temps reel, statistiques et persistance dans des fichiers texte.

Le projet s'appuie uniquement sur les notions fondamentales du langage C : structures et `typedef`, pointeurs et allocation dynamique (`malloc`/`free`), modularite (`.h`/`.c`), liste chainee, files FIFO, pile LIFO, arbre binaire de recherche (ABR) et fichiers texte.

## 1. Structures de donnees

| Structure | Type C | Role |
| :--- | :--- | :--- |
| Liste chainee | `Liste` (`NoeudListe*`) | Stockage dynamique de l'ensemble des patients enregistres |
| 3 files FIFO | `File files[3]` (`tete`, `queue`) | Salles d'attente par niveau de gravite (Salle 1 : Urgent, Salle 2 : Moyen, Salle 3 : Faible) |
| Pile LIFO | `Pile` (`sommet`) | Historique temporaire des sorties de consultation de la session |
| Arbre binaire de recherche | `Arbre` (`NoeudArbre*`) | Garantie d'unicite et recherche rapide d'un patient par ID (`001` a `999`) |
| Tableau statique | `SALLE tab_SALLE[3]` | Gestion des 3 salles de consultation (`NB_SALLES = 3`) |

## 2. Organisation des fichiers

| Fichier | Contenu |
| :--- | :--- |
| `main.c` | Boucle principale, menu interactif, recherche par ID, liberation memoire |
| `structures.h` / `structures.c` | Definition et primitives de `Patient`, `Liste`, `File`, `Pile` et `Arbre` |
| `affichage.h` / `affichage.c` | Couleurs ANSI, cadres alignes, menu principal, formatage de l'heure, nettoyage du buffer |
| `admission.h` / `admission.c` | Generation d'ID unique (`001` a `999`) et saisie securisee d'un patient |
| `gestion_files.h` / `gestion_files.c` | Gestion des 3 files par gravite, alerte de saturation, escalade automatique, affichage |
| `consultation.h` / `consultation.c` | Gestion des 3 salles de consultation : prise en charge depuis la salle 1 et fin de soin |
| `statistiques.h` / `statistiques.c` | Tableau de bord en temps reel et statistiques detaillees du service |
| `fichier.h` / `fichier.c` | Chargement et sauvegarde de `patients.txt` et archivage dans `historique.txt` |
| `Makefile` | Compilation et nettoyage du projet |
| `patients.txt` | Fichier de donnees initiales des patients |
| `historique.txt` | Archive permanente des patients sortis apres consultation |

## 3. Fonctionnalites et regles metier

- **Admission et tri par gravite** : attribution automatique d'un ID unique (`001` a `999`) et insertion dans la salle d'attente correspondant a la gravite (`1` = Urgent, `2` = Moyen, `3` = Faible).
- **Capacite des salles d'attente** : chaque salle d'attente a une capacite maximale de `10` patients (`CAPACITE_FILE = 10`) avec declenchement d'une alerte visuelle en cas de saturation.
- **Escalade automatique** : afin d'eviter une attente excessive, un patient en salle d'attente 2 passe automatiquement en salle 1 apres `520` secondes (`SEUIL_2_VERS_1`), et un patient en salle 3 passe en salle 2 apres `600` secondes (`SEUIL_3_VERS_2`).
- **Consultation** : appel du patient le plus ancien de la salle d'attente 1 (FIFO) vers une salle de consultation libre, calcul du temps d'attente (`Tat`), puis validation de sortie (`Ts`) et empilement dans l'historique temporaire.
- **Tableau de bord et statistiques** : suivi en temps reel de l'occupation des salles, du nombre d'escalades, de la repartition par gravite, du temps d'attente moyen et de l'age moyen.
- **Persistance texte** : sauvegarde des patients dans `patients.txt` et archivage de la pile d'historique temporaire dans `historique.txt`.

## 4. Menu principal

| Choix | Action |
| :--- | :--- |
| `1` | Saisir un nouveau patient |
| `2` | Afficher les 3 salles d'attente (`S1` / `S2` / `S3`) |
| `3` | Appeler un patient de la salle d'attente 1 en consultation |
| `4` | Terminer une consultation |
| `5` | Tableau de bord du service |
| `6` | Rechercher un patient par ID |
| `7` | Afficher tous les patients |
| `8` | Historique (temporaire et permanent) |
| `9` | Statistiques du service |
| `10` | Sauvegarder |
| `0` | Quitter |

## 5. Format des fichiers texte (`patients.txt` et `historique.txt`)

Chaque ligne represente un patient au format CSV separe par des points-virgules :

```text
id;nom;age;gravite;motif;ta;ts;tat
```

- `ta = 0` : l'heure d'arrivee est initialisee a l'heure courante au lancement du programme.
- `ts = 0` : le patient n'est pas encore sorti et est place automatiquement dans la file correspondant a sa gravite.

## 6. Compilation et execution

Avec le `Makefile` :

```bash
make
./urgences
```

Sans `Makefile` (compilation manuelle avec `gcc`) :

```bash
gcc -Wall -Wextra -std=c11 main.c structures.c affichage.c admission.c gestion_files.c consultation.c statistiques.c fichier.c -o urgences
./urgences
```

Sous Windows (PowerShell / CMD) :

```powershell
.\urgences.exe
```

> **Remarque :** L'interface utilise des codes couleur ANSI pour l'affichage dans le terminal.
