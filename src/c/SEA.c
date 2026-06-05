#include "SEA.h"

int commande_existe(const char *nom_commande)
{
    char cmd[256];

    snprintf(cmd, sizeof(cmd), "command -v %s >/dev/null 2>&1", nom_commande);
    return system(cmd) == 0;
}

int executer_et_capturer(const char *commande, char *tampon_sortie, size_t taille_tampon)
{
    FILE *flux;
    size_t total;
    size_t lus;

    flux = popen(commande, "r");
    
    if (!flux) 
    {
        if (taille_tampon > 0)
        {
            tampon_sortie[0] = '\0';
        }
        return -1;
    }
    
    total = 0;
    tampon_sortie[0] = '\0';
    
    while (taille_tampon > 1 && !feof(flux)) 
    {
        lus = fread(tampon_sortie + total, 1, taille_tampon - 1 - total, flux);
        if (lus == 0)
        {
            break;
        }
        total += lus;
    }
    
    tampon_sortie[total] = '\0';
    tampon_sortie[strcspn(tampon_sortie, "\r\n")] = 0;
    
    return pclose(flux);
}

void executer_et_afficher(const char *commande)
{
    char ligne[1024];
    FILE *flux;

    flux = popen(commande, "r");
    
    if (!flux)
    {
        return;
    }
    
    while (fgets(ligne, sizeof(ligne), flux))
    {
        fputs(ligne, stdout);
    }
    
    pclose(flux);
}

void afficher_titre_section(const char *titre)
{
    printf("\n%s[#] %s%s\n", COULEUR_TITRE, titre, FIN_COULEUR);
}

void afficher_champ_commande(const char *etiquette, const char *commande)
{
    char valeur[TAILLE_SORTIE];

    executer_et_capturer(commande, valeur, sizeof(valeur));
    printf("%s%s\n", etiquette, valeur);
}

void extraire_informations_os(char *nom_os, size_t taille_nom, char *version_os, size_t taille_version)
{
    FILE *fichier;
    char ligne[256];
    char *valeur;
    size_t len;

    fichier = fopen("/etc/os-release", "r");
    nom_os[0] = version_os[0] = '\0';
    
    if (!fichier)
    {
        return;
    }
    
    while (fgets(ligne, sizeof(ligne), fichier)) 
    {
        if (strncmp(ligne, "NAME=", 5) == 0) 
        {
            valeur = ligne + 5;
            valeur[strcspn(valeur, "\r\n")] = 0;
            
            if (*valeur == '"') 
            {
                valeur++;
            }
            
            len = strlen(valeur);
            if (len > 0 && valeur[len - 1] == '"') 
            {
                valeur[len - 1] = '\0';
            }
            
            snprintf(nom_os, taille_nom, "%s", valeur);
        } 
        else if (strncmp(ligne, "VERSION_ID=", 11) == 0) 
        {
            valeur = ligne + 11;
            valeur[strcspn(valeur, "\r\n")] = 0;
            
            if (*valeur == '"') 
            {
                valeur++;
            }
            
            len = strlen(valeur);
            if (len > 0 && valeur[len - 1] == '"') 
            {
                valeur[len - 1] = '\0';
            }
            
            snprintf(version_os, taille_version, "%s", valeur);
        }
    }
    fclose(fichier);
}

// Section 1 : Métadonnées
void afficher_metadonnees(void)
{
    char tampon_date[64];
    time_t temps_actuel;
    struct tm heure_locale;
    const char *utilisateur;

    temps_actuel = time(NULL);
    
    localtime_r(&temps_actuel, &heure_locale);
    strftime(tampon_date, sizeof(tampon_date), "%Y-%m-%d %H:%M:%S", &heure_locale);

    utilisateur = getenv("USER");
    if (!utilisateur) 
    {
        utilisateur = "Inconnu";
    }

    afficher_titre_section("MÉTA-INFORMATIONS");
    printf("Date du rapport    : %s\n", tampon_date);
    printf("Exécuté par        : %s\n", utilisateur);
    printf("Script de capture  : Version C-2.0\n");
}

// Section 2 : OS et Kernel
void afficher_systeme_exploitation(void)
{
    char nom_distribution[128] = "";
    char version_distribution[64] = "";
    struct utsname details_noyau;
    char fuseau_horaire[16];
    char date_demarrage[32];

    afficher_titre_section("SYSTÈME D'EXPLOITATION & NOYAU");
    
    extraire_informations_os(nom_distribution, sizeof(nom_distribution), version_distribution, sizeof(version_distribution));
    
    if (nom_distribution[0]) 
    {
        printf("Distribution       : %s %s\n", nom_distribution, version_distribution);
    } 
    else if (uname(&details_noyau) == 0) 
    {
        printf("Distribution       : %s\n", details_noyau.sysname);
    }

    if (uname(&details_noyau) == 0)
    {
        printf("Version du noyau   : %s\n", details_noyau.release);
    }

    afficher_champ_commande("Nom de la machine  : ", "hostname 2>/dev/null");
    afficher_champ_commande("FQDN               : ", "hostname -f 2>/dev/null || hostname");

    executer_et_capturer("date +%Z", fuseau_horaire, sizeof(fuseau_horaire));
    printf("Fuseau horaire     : %s\n", fuseau_horaire);

    afficher_champ_commande("Temps d'activité   : ", "uptime -p 2>/dev/null");

    executer_et_capturer("uptime -s 2>/dev/null", date_demarrage, sizeof(date_demarrage));
    printf("Date de démarrage  : %s\n", date_demarrage);
}

// Section 3 : Matériel
void afficher_materiel(void)
{
    char cpu_coeurs[8] = "";
    char cpu_sockets[8] = "";
    char total_coeurs[8] = "";
    long nb_coeurs;
    char freq_max[16] = "N/A";
    char freq_min[16] = "N/A";
    char freq_actuelle[16] = "";
    char temporaire[16];
    char temperature[16];

    afficher_titre_section("MATÉRIEL (CPU, RAM, DISQUES)");

    afficher_champ_commande("Modèle CPU         : ", "lscpu | grep \"Model name:\" | sed -r 's/Model name:\\s+//g'");
    afficher_champ_commande("Architecture       : ", "uname -m");

    executer_et_capturer("lscpu | grep \"^Core(s) per socket:\" | awk '{print $4}'", cpu_coeurs, sizeof(cpu_coeurs));
    executer_et_capturer("lscpu | grep \"^Socket(s):\" | awk '{print $2}'", cpu_sockets, sizeof(cpu_sockets));
    
    nb_coeurs = strtol(cpu_coeurs, NULL, 10) * strtol(cpu_sockets, NULL, 10);
    snprintf(total_coeurs, sizeof(total_coeurs), "%ld", nb_coeurs);
    printf("Cœurs Physiques    : %s\n", total_coeurs);

    afficher_champ_commande("Cœurs Logiques     : ", "nproc");
    
    if (executer_et_capturer("lscpu | grep \"CPU max MHz:\" | awk '{print $4}'", temporaire, sizeof(temporaire)) == 0 && temporaire[0])
    {
        snprintf(freq_max, sizeof(freq_max), "%s", temporaire);
    }
    
    if (executer_et_capturer("lscpu | grep \"CPU min MHz:\" | awk '{print $4}'", temporaire, sizeof(temporaire)) == 0 && temporaire[0])
    {
        snprintf(freq_min, sizeof(freq_min), "%s", temporaire);
    }
        
    executer_et_capturer("lscpu | grep \"CPU MHz:\" | awk '{print $3}'", freq_actuelle, sizeof(freq_actuelle));
    printf("Fréquence (Max/Min): %s MHz / %s MHz\n", freq_max, freq_min);
    printf("Fréquence Actuelle : %s MHz\n", freq_actuelle);

    executer_et_capturer("cat /sys/class/thermal/thermal_zone0/temp 2>/dev/null | awk '{print $1/1000 \" °C\"}'", temperature, sizeof(temperature));
    
    if (!temperature[0])
    {
        strcpy(temperature, "N/A");
    }
    
    printf("Température CPU    : %s\n", temperature);

    printf("\n--- Mémoire & Swap ---\n");
    executer_et_afficher("free -h | awk 'NR==1{print \"       \" $1 \"       \" $2 \"       \" $3 \"       \" $4 \"    \" $6} NR>1{print $0}'");

    printf("\n--- Stockage (Partition Racine /) ---\n");
    executer_et_afficher("df -h / | awk 'NR==1 || NR==2'");
    afficher_champ_commande("Nombre de disques physiques : ", "lsblk -d -o NAME,TYPE | grep -c disk");

    printf("\n--- Toutes les Partitions Actives (Hors tmpfs) ---\n");
    executer_et_afficher("df -Th | grep -vE '^tmpfs|^devtmpfs'");
}

// Section 4 : Réseau
void afficher_reseau(void)
{
    char interface[32] = "";
    char cmd[256];
    char ip[32];
    char masque[16];
    char mac[32];
    char connexions[16];

    afficher_titre_section("RÉSEAU");
    executer_et_capturer("ip route | grep default | awk '{print $5}' | head -n1", interface, sizeof(interface));

    printf("Interface principale: %s\n", interface);

    if (interface[0]) 
    {
        snprintf(cmd, sizeof(cmd), "ip -4 addr show %s 2>/dev/null | grep -oP '(?<=inet\\s)\\d+(\\.\\d+){3}'", interface);
        executer_et_capturer(cmd, ip, sizeof(ip));
        printf("Adresse IP Privée   : %s\n", ip);

        snprintf(cmd, sizeof(cmd), "ip -4 addr show %s 2>/dev/null | grep -oP '(?<=inet\\s)\\d+(\\.\\d+){3}/\\d+' | cut -d/ -f2", interface);
        executer_et_capturer(cmd, masque, sizeof(masque));
        printf("Masque Sous-Réseau  : /%s\n", masque);

        snprintf(cmd, sizeof(cmd), "ip link show %s 2>/dev/null | awk '/ether/ {print $2}'", interface);
        executer_et_capturer(cmd, mac, sizeof(mac));
        printf("Adresse MAC         : %s\n", mac);
    }
    else
    {
        printf("Adresse IP Privée   : \n");
        printf("Masque Sous-Réseau  : /\n");
        printf("Adresse MAC         : \n");
    }

    afficher_champ_commande("Adresse IP Publique : ", "curl -s --max-time 3 https://api.ipify.org || echo \"N/A\"");
    afficher_champ_commande("Passerelle (GW)     : ", "ip route | grep default | awk '{print $3}' | head -n1");
    afficher_champ_commande("Serveurs DNS        : ", "grep '^nameserver' /etc/resolv.conf | awk '{print $2}' | paste -sd, -");
    afficher_champ_commande("Interfaces actives  : ", "ip link show up | grep 'state UP' | awk '{print $2}' | tr -d ':' | paste -sd, -");
    
    executer_et_capturer("ss -tun | tail -n +2 | wc -l", connexions, sizeof(connexions));
    printf("Connexions réseau   : %s actives\n", connexions);
}

// Section 5 : Charge globale
void afficher_charge_et_processus(void)
{
    char cpu_inactif[16] = "";
    char charge_cpu[64] = ""; 

    afficher_titre_section("CHARGE SYSTÈME & TOP PROCESSUS");

    afficher_champ_commande("Processus totaux    : ", "ps -e | wc -l");
    afficher_champ_commande("Charge moyenne (1m, 5m, 15m) : ", "cat /proc/loadavg | awk '{print $1 \", \" $2 \", \" $3}'");
    
    executer_et_capturer("top -bn1 | grep \"Cpu(s)\" | sed \"s/.*, *\\([0-9.]*\\)%* id.*/\\1/\"", cpu_inactif, sizeof(cpu_inactif));
    
    if (cpu_inactif[0]) 
    {
        snprintf(charge_cpu, sizeof(charge_cpu), "awk \"BEGIN {print 100 - %s}\" 2>/dev/null", cpu_inactif);
        executer_et_capturer(charge_cpu, charge_cpu, sizeof(charge_cpu));
        printf("Utilisation globale CPU      : %s %%\n", charge_cpu);
    } 
    else
    {
        printf("Utilisation globale CPU      : N/A %%\n");
    }

    printf("\n--- Top 3 Processus les plus gourmands en CPU ---\n");
    executer_et_afficher("ps -eo pid,comm,%cpu --sort=-%cpu | head -n 4");

    printf("\n--- Top 3 Processus les plus gourmands en MÉMOIRE ---\n");
    executer_et_afficher("ps -eo pid,comm,%mem --sort=-%mem | head -n 4");
}

// Section 6 : Environnements
void afficher_logiciels_et_paquets(void)
{
    afficher_titre_section("LOGICIELS & PAQUETS");

    if (commande_existe("apt")) 
    {
        printf("Gestionnaire       : APT (Debian/Ubuntu)\n");
        afficher_champ_commande("Paquets installés  : ", "dpkg-query -f '${binary:Package}\\n' -W | wc -l");
        afficher_champ_commande("Mises à jour dispo : ", "apt list --upgradable 2>/dev/null | grep -v Listing | wc -l");
    } 
    else if (commande_existe("rpm")) 
    {
        printf("Gestionnaire       : RPM/YUM (RHEL/CentOS)\n");
        afficher_champ_commande("Paquets installés  : ", "rpm -qa | wc -l");
        afficher_champ_commande("Mises à jour dispo : ", "yum check-update -q | grep -v \"^$\" | wc -l");
    }
    else if (commande_existe("pacman")) 
    {
        printf("Gestionnaire       : PACMAN (Arch)\n");
        afficher_champ_commande("Paquets installés  : ", "pacman -Q | wc -l");
        afficher_champ_commande("Mises à jour dispo : ", "pacman -Qu | wc -l");
    } 
    else 
    {
        printf("Gestionnaire       : Inconnu\n");
    }

    afficher_champ_commande("Version Bash       : ", "bash -c 'echo $BASH_VERSION' 2>/dev/null");
    afficher_champ_commande("Version Python 3   : ", "python3 --version 2>/dev/null | awk '{print $2}' || echo \"N/A\"");
    afficher_champ_commande("Version GCC        : ", "gcc --version 2>/dev/null | head -n1 | grep -oP '\\d+\\.\\d+\\.\\d+' | head -n1 || echo \"N/A\"");
}

// Section 7 : Sécurité
void afficher_securite_utilisateurs(void)
{
    afficher_titre_section("SÉCURITÉ & UTILISATEURS");

    afficher_champ_commande("Utilisateurs locaux (total)     : ", "wc -l < /etc/passwd");
    afficher_champ_commande("Utilisateurs connectés (actifs) : ", "who | wc -l");
    afficher_champ_commande("Sessions SSH actives            : ", "ss -tn state established | grep -c ':22'");
    afficher_champ_commande("Privilèges Sudo de l'initiateur : ", "timeout 1 sudo -n -l 2>/dev/null >/dev/null && echo \"OUI (Root/Sudoer)\" || echo \"NON (Utilisateur standard)\"");

    printf("\n--- Sessions Actives Détaillées ---\n");
    executer_et_afficher("who | awk '{print \"Utilisateur: \" $1 \" | Terminal: \" $2 \" | Connexion: \" $3 \" \" $4}'");
}

int main()
{
    setenv("LC_ALL", "C", 1);
    setenv("LANG", "C", 1);
    setlocale(LC_ALL, "C");

    printf("%s==================================================\n", COULEUR_SECTION);
    printf("   RECUPERATION D'INFORMATION SUR LE SERVEUR LINUX\n");
    printf("==================================================%s\n", FIN_COULEUR);

    afficher_metadonnees();
    afficher_systeme_exploitation();
    afficher_materiel();
    afficher_reseau();
    afficher_charge_et_processus();
    afficher_logiciels_et_paquets();
    afficher_securite_utilisateurs();

    printf("\n%s==================================================%s\n", COULEUR_SECTION, FIN_COULEUR);
    return (0);
}