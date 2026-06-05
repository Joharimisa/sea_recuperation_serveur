#!/bin/bash
export LC_ALL=C

C1="\033[1;36m"
C2="\033[1;33m"
NC="\033[0m"

echo -e "${C1}=================================================="
echo -e "       RECUPERATION D'INFORMATION SUR LE SERVEUR LINUX"
echo -e "==================================================${NC}"

# Meta
echo -e "\n${C2}MÉTA-INFORMATIONS${NC}"
echo "Date du rapport: $(date +"%Y-%m-%d %H:%M:%S")"
echo "Exécuté par: $(whoami)"
echo "Script de capture: Version 2.0"

# OS
echo -e "\n${C2}SYSTÈME D'EXPLOITATION & NOYAU${NC}"
if [ -f /etc/os-release ]; then
    . /etc/os-release
    echo "Distribution: $NAME $VERSION_ID"
else
    echo "Distribution: $(uname -s)"
fi
echo "Version du noyau: $(uname -r)"
echo "Nom de la machine: $(hostname)"
echo "FQDN: $(hostname -f 2>/dev/null || hostname)"
echo "Fuseau horaire: $(date +%Z)"
echo "Temps d'activité: $(uptime -p)"
echo "Date de démarrage: $(uptime -s || echo 'N/A')"

# HW
echo -e "\n${C2}MATÉRIEL (CPU, RAM, DISQUES)${NC}"
echo "Modèle CPU: $(lscpu | grep "Model name:" | sed -r 's/Model name:\s+//g')"
echo "Architecture: $(uname -m)"
echo "Cœurs Physiques: $(( $(lscpu | grep "^Core(s) per socket:" | awk '{print $4}') * $(lscpu | grep "^Socket(s):" | awk '{print $2}') ))"
echo "Cœurs Logiques: $(nproc)"
echo "Fréquence (Max/Min): $(lscpu | grep "CPU max MHz:" | awk '{print $4}' || echo "N/A") MHz / $(lscpu | grep "CPU min MHz:" | awk '{print $4}' || echo "N/A") MHz"
echo "Fréquence Actuelle: $(lscpu | grep "CPU MHz:" | awk '{print $3}' || echo "N/A") MHz"
echo "Température CPU: $(cat /sys/class/thermal/thermal_zone0/temp 2>/dev/null | awk '{print $1/1000 " °C"}' || echo "N/A")"

echo -e "\n--- Mémoire & Swap ---"
free -h

echo -e "\n--- Stockage (Partition Racine /) ---"
df -h /
echo "Nombre de disques physiques: $(lsblk -d | grep -c disk)"

echo -e "\n--- Toutes les Partitions Actives ---"
df -Th | grep -vE '^tmpfs|^devtmpfs'

# Net
echo -e "\n${C2}RÉSEAU${NC}"
main_iface=$(ip route | grep default | awk '{print $5}' | head -n1)
echo "Interface principale: $main_iface"
if [ -n "$main_iface" ]; then
    ip_full=$(ip -4 addr show $main_iface 2>/dev/null | grep inet | awk '{print $2}')
    echo "Adresse IP Privée: $(echo $ip_full | cut -d/ -f1)"
    echo "Masque Sous-Réseau: /$(echo $ip_full | cut -d/ -f2)"
    echo "Adresse MAC: $(ip link show $main_iface 2>/dev/null | awk '/ether/ {print $2}')"
fi
echo "Adresse IP Publique: $(curl -s --max-time 3 https://api.ipify.org || echo "N/A")"
echo "Passerelle (GW): $(ip route | grep default | awk '{print $3}' | head -n1)"
echo "Serveurs DNS: $(grep '^nameserver' /etc/resolv.conf | awk '{print $2}' | paste -sd, -)"
echo "Interfaces actives: $(ip link show up | grep 'state UP' | awk '{print $2}' | tr -d ':' | paste -sd, -)"
echo "Connexions réseau: $(ss -tun | tail -n +2 | wc -l) actives"

# CPU
echo -e "\n${C2}CHARGE SYSTÈME & TOP PROCESSUS${NC}"
echo "Processus totaux: $(ps -e | wc -l)"
echo "Charge moyenne: $(cat /proc/loadavg | awk '{print $1 ", " $2 ", " $3}')"
idle=$(top -bn1 | grep "Cpu(s)" | sed "s/.*, *\([0-9.]*\)%* id.*/\1/")
echo "Utilisation globale CPU: $(awk "BEGIN {print 100 - $idle}" 2>/dev/null || echo "N/A") %"

echo -e "\n--- Top 3 Processus CPU ---"
ps -eo pid,comm,%cpu --sort=-%cpu | head -n 4

echo -e "\n--- Top 3 Processus MÉMOIRE ---"
ps -eo pid,comm,%mem --sort=-%mem | head -n 4

# Pkg
echo -e "\n${C2}LOGICIELS & PAQUETS${NC}"
echo "Gestionnaire: APT (Debian/Ubuntu)"
echo "Paquets installés: $(dpkg -l | grep '^ii' | wc -l)"
echo "Mises à jour dispo: $(apt list --upgradable 2>/dev/null | grep -v Listing | wc -l)"
echo "Version Bash: $BASH_VERSION"
echo "Version Python 3: $(python3 --version 2>/dev/null || echo "N/A")"
echo "Version GCC: $(gcc --version 2>/dev/null | head -n1 || echo "N/A")"

# Sec
echo -e "\n${C2}SÉCURITÉ & UTILISATEURS${NC}"
echo "Utilisateurs locaux (total): $(wc -l < /etc/passwd)"
echo "Utilisateurs connectés (actifs): $(who | wc -l)"
echo "Sessions SSH actives: $(ss -tn state established | grep -c ':22')"
echo "Privilèges Sudo de l'initiateur: $(timeout 1 sudo -n -l 2>/dev/null >/dev/null && echo "OUI" || echo "NON")"

echo -e "\n--- Sessions Actives Détaillées ---"
who | awk '{print "User: " $1 " | Tty: " $2 " | Time: " $3 " " $4}'

echo -e "\n${C1}==================================================${NC}"