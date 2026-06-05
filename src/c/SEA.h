#ifndef SEA_H
#define SEA_H

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <locale.h>
#include <time.h>
#include <sys/utsname.h>

#define COULEUR_SECTION "\033[1;36m"
#define COULEUR_TITRE   "\033[1;33m"
#define FIN_COULEUR     "\033[0m"

#define TAILLE_COMMANDE  1024
#define TAILLE_SORTIE    4096

int commande_existe(const char *nom_commande);
int executer_et_capturer(const char *commande, char *tampon_sortie, size_t taille_tampon);
void executer_et_afficher(const char *commande);
void afficher_titre_section(const char *titre);
void afficher_champ_commande(const char *etiquette, const char *commande);
void extraire_informations_os(char *nom_os, size_t taille_nom, char *version_os, size_t taille_version);

void afficher_metadonnees(void);
void afficher_systeme_exploitation(void);
void afficher_materiel(void);
void afficher_reseau(void);
void afficher_charge_et_processus(void);
void afficher_logiciels_et_paquets(void);
void afficher_securite_utilisateurs(void);

#endif
