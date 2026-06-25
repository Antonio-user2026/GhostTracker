# 👻 GhostTracker

```
  ██████╗ ██╗  ██╗ ██████╗ ███████╗████████╗
 ██╔════╝ ██║  ██║██╔═══██╗██╔════╝╚══██╔══╝
 ██║  ███╗███████║██║   ██║███████╗   ██║   
 ██║   ██║██╔══██║██║   ██║╚════██║   ██║   
 ╚██████╔╝██║  ██║╚██████╔╝███████║   ██║   
  ╚═════╝ ╚═╝  ╚═╝ ╚═════╝ ╚══════╝   ╚═╝  

  ████████╗██████╗  █████╗  ██████╗██╗  ██╗███████╗██████╗ 
  ╚══██╔══╝██╔══██╗██╔══██╗██╔════╝██║ ██╔╝██╔════╝██╔══██╗
     ██║   ██████╔╝███████║██║     █████╔╝ █████╗  ██████╔╝
     ██║   ██╔══██╗██╔══██║██║     ██╔═██╗ ██╔══╝  ██╔══██╗
     ██║   ██║  ██║██║  ██║╚██████╗██║  ██╗███████╗██║  ██║
     ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝
```

> **Outil OSINT en ligne de commande développé en C**  
> Auteur : **GhostRunner** | Version : `1.0.0` | Langage : `C11`

---

## 📋 Table des matières

1. [Présentation](#-présentation)
2. [Fonctionnalités](#-fonctionnalités)
3. [Architecture du projet](#-architecture-du-projet)
4. [Prérequis et dépendances](#-prérequis-et-dépendances)
5. [Installation](#-installation)
6. [Configuration des clés API](#-configuration-des-clés-api)
7. [Utilisation](#-utilisation)
8. [Détail des modules](#-détail-des-modules)
9. [Exemples de sorties](#-exemples-de-sorties)
10. [Cadre légal et éthique](#-cadre-légal-et-éthique)
11. [Feuille de route](#-feuille-de-route)
12. [Licence](#-licence)

---

## 🔍 Présentation

**GhostTracker** est un outil OSINT (**Open Source Intelligence**) en ligne de commande écrit en **C pur**, conçu dans le cadre d'un projet académique de Master II en Cybersécurité.

Il permet de collecter des informations **publiquement disponibles** à partir de trois types d'identifiants numériques :

| Identifiant | Ce que GhostTracker recherche |
|---|---|
| 📱 Numéro de téléphone | Pays, opérateur, type de ligne, région, liens réseaux sociaux |
| 📧 Adresse e-mail | Fuites de données (HIBP), validation (Hunter.io), présence en ligne |
| 👤 Nom d'utilisateur | Présence sur 30+ plateformes simultanément, détails GitHub |

L'outil s'inscrit dans la même famille que des projets reconnus comme **Sherlock**, **PhoneInfoga** ou **theHarvester**, mais avec la particularité d'être implémenté en **C natif** avec multithreading POSIX.

---

## ✨ Fonctionnalités

### Module Téléphone (`-p`)
- ✅ Validation du format E.164 international
- ✅ Interrogation de l'API **NumVerify** (pays, opérateur, type de ligne, région)
- ✅ Génération de liens de recherche directe (Truecaller, Sync.me, WhatsApp, Telegram, Google)
- ✅ Sauvegarde optionnelle des résultats

### Module E-mail (`-e`)
- ✅ Validation syntaxique de l'adresse
- ✅ Vérification dans les **fuites de données** via **HaveIBeenPwned** (HIBP v3)
- ✅ Affichage du nom et du nombre de chaque fuite trouvée
- ✅ Validation avancée via **Hunter.io** (score de délivrabilité, détection d'adresses jetables, webmail, enregistrements MX)
- ✅ Vérification **Gravatar**
- ✅ Liens de recherche sur Google, LinkedIn, Facebook, Twitter/X

### Module Username (`-u`)
- ✅ Vérification simultanée sur **30+ plateformes** en parallèle (pthreads)
- ✅ Plateformes couvertes : GitHub, GitLab, Reddit, Twitter/X, Instagram, TikTok, Twitch, YouTube, LinkedIn, Steam, Keybase, HackerNews, Medium, Pastebin, etc.
- ✅ Enrichissement automatique via l'**API GitHub** publique (nom, bio, localisation, e-mail, repos)
- ✅ Affichage des URLs des comptes trouvés

### Fonctionnalités transversales
- ✅ **Multithreading** POSIX pour les vérifications de username (vitesse x10+)
- ✅ **Mode verbeux** (`-v`) : affiche les réponses JSON brutes pour le débogage
- ✅ **Sauvegarde** des résultats dans un fichier texte horodaté (`-o`)
- ✅ **Combinaison** de plusieurs modules en une seule commande
- ✅ Codes couleurs ANSI pour une lecture claire en terminal
- ✅ Horodatage de début et de fin d'analyse

---

## 📁 Architecture du projet

```
GhostTracker/
│
├── src/                        # Code source C
│   ├── main.c                  # Point d'entrée, parsing des arguments
│   ├── phone_lookup.c          # Module recherche téléphone
│   ├── email_lookup.c          # Module recherche e-mail
│   ├── username_lookup.c       # Module recherche username (threaded)
│   ├── http_client.c           # Wrapper libcurl (GET, HEAD)
│   └── utils.c                 # Utilitaires (JSON, couleurs, fichiers...)
│
├── include/                    # Headers C
│   ├── config.h                # Clés API (à ne pas commiter !)
│   ├── http_client.h
│   ├── phone_lookup.h
│   ├── email_lookup.h
│   ├── username_lookup.h
│   └── utils.h
│
├── output/                     # Dossier des rapports (auto-créé)
├── obj/                        # Objets de compilation (auto-créé)
├── Makefile                    # Système de build
├── .gitignore                  # Fichiers à exclure de Git
└── README.md                   # Ce fichier
```

### Diagramme de dépendances des modules

```
main.c
 ├── phone_lookup.c ──┐
 ├── email_lookup.c ──┼──► http_client.c (libcurl)
 ├── username_lookup.c┤        ▲
 └── utils.c ◄────────┘        │
      (partagé par tous)       │
                         (libcurl + libpthread)
```

---

## 🛠 Prérequis et dépendances

### Système
- Linux / macOS (Ubuntu 20.04+ recommandé)
- GCC ≥ 9 ou Clang ≥ 10
- Make

### Bibliothèques C
| Bibliothèque | Usage | Installation |
|---|---|---|
| `libcurl` | Requêtes HTTP/HTTPS | `sudo apt install libcurl4-openssl-dev` |
| `pthread` | Multithreading | Inclus dans la glibc (Linux) |

### APIs externes (clés requises)
| API | Usage | Gratuit ? | Lien |
|---|---|---|---|
| NumVerify | Infos numéros de téléphone | ✅ 1 000 req/mois | [numverify.com](https://numverify.com) |
| HaveIBeenPwned | Fuites de données e-mail | ⚠️ ~3.50$/mois | [haveibeenpwned.com](https://haveibeenpwned.com/API/Key) |
| Hunter.io | Validation e-mail | ✅ 25 req/mois | [hunter.io](https://hunter.io) |
| GitHub API | Profil utilisateur | ✅ Sans clé (60 req/h) | Automatique |

---

## ⚙️ Installation

### 1. Cloner le dépôt

```bash
git clone https://github.com/ghostrunner/ghosttracker.git
cd GhostTracker
```

### 2. Vérifier les dépendances

```bash
make check-deps
```

### 3. Installer libcurl si nécessaire

```bash
# Debian / Ubuntu
sudo apt update && sudo apt install libcurl4-openssl-dev

# Arch Linux
sudo pacman -S curl

# macOS (Homebrew)
brew install curl
```

### 4. Compiler

```bash
make
```

Le binaire `./ghosttracker` sera créé à la racine du projet.

### 5. (Optionnel) Installer globalement

```bash
sudo make install
# Disponible partout en tant que : ghosttracker
```

### Compilation en mode debug (avec AddressSanitizer)

```bash
make debug
```

---

## 🔑 Configuration des clés API

Ouvrez le fichier `include/config.h` et remplacez les valeurs :

```c
/* Clé NumVerify */
#define NUMVERIFY_API_KEY   "votre_vrai_clé_ici"

/* Clé HaveIBeenPwned */
#define HIBP_API_KEY        "votre_vrai_clé_ici"

/* Clé Hunter.io */
#define HUNTER_API_KEY      "votre_vrai_clé_ici"
```

> ⚠️ **IMPORTANT** : `config.h` est dans le `.gitignore`. Ne le commitez jamais avec de vraies clés. Utilisez des variables d'environnement pour les déploiements en production.

---

## 🚀 Utilisation

### Syntaxe

```bash
ghosttracker [OPTIONS]
```

### Options disponibles

| Option | Description | Exemple |
|---|---|---|
| `-p <phone>` | Recherche par numéro de téléphone | `-p +261340000000` |
| `-e <email>` | Recherche par adresse e-mail | `-e user@gmail.com` |
| `-u <username>` | Recherche par nom d'utilisateur | `-u ghostrunner` |
| `-o <file>` | Sauvegarder les résultats | `-o rapport.txt` |
| `-v` | Mode verbeux (réponses brutes) | `-v` |
| `-h` | Afficher l'aide | `-h` |

### Exemples de commandes

```bash
# Recherche téléphone seul
./ghosttracker -p +261340000000

# Recherche e-mail avec sauvegarde
./ghosttracker -e target@example.com -o output/rapport.txt

# Recherche username en mode verbeux
./ghosttracker -u ghostrunner -v

# Recherche complète (tous les modules)
./ghosttracker -p +33612345678 -e user@mail.com -u johndoe -o output/full.txt

# Afficher l'aide
./ghosttracker -h
```

---

## 🔬 Détail des modules

### `phone_lookup.c` — Module Téléphone

**Flux d'exécution :**
1. Validation du format (commence par `+`, chiffres uniquement)
2. Requête GET vers l'API NumVerify
3. Parsing JSON manuel des champs : `valid`, `country_name`, `location`, `carrier`, `line_type`, `international_format`, etc.
4. Affichage formaté avec codes couleur
5. Génération des liens de recherche manuelle
6. Sauvegarde optionnelle

**APIs utilisées :**
- `apilayer.net/api/validate` (NumVerify)

---

### `email_lookup.c` — Module E-mail

**Flux d'exécution :**
1. Validation syntaxique (présence `@`, domaine valide)
2. Requête HIBP (`/api/v3/breachedaccount/<email>`) avec header `hibp-api-key`
   - HTTP 200 → fuites trouvées → extraction et affichage de chaque fuite
   - HTTP 404 → aucune fuite connue
3. Requête Hunter.io (`/v2/email-verifier`) → score, MX, SMTP, type
4. Lien Gravatar (vérification manuelle)
5. Liens de recherche Google, LinkedIn, Facebook, Twitter/X

**APIs utilisées :**
- `haveibeenpwned.com/api/v3` (HIBP)
- `api.hunter.io/v2` (Hunter.io)

---

### `username_lookup.c` — Module Username

**Flux d'exécution :**
1. Allocation d'un tableau de `ThreadArg` (un par plateforme)
2. Lancement de **N threads POSIX** simultanément
3. Chaque thread envoie une requête **HEAD** à l'URL de la plateforme
4. Si HTTP 200 → compte trouvé → affichage protégé par `pthread_mutex`
5. `pthread_join` sur tous les threads → comptage final
6. Si GitHub trouvé → requête complémentaire sur `api.github.com/users/<username>`

**Plateformes vérifiées (extrait) :**

| Catégorie | Plateformes |
|---|---|
| Développement | GitHub, GitLab, Dev.to, Medium, HackerOne, BugCrowd |
| Réseaux sociaux | Twitter/X, Instagram, TikTok, Reddit, Pinterest, Tumblr, Mastodon |
| Streaming/Jeux | Twitch, YouTube, Steam, SoundCloud, Spotify, Xbox |
| Professionnels | LinkedIn, AngelList |
| Divers | Keybase, Pastebin, Gravatar, Flickr, Vimeo, HackerNews |

---

### `http_client.c` — Client HTTP

Wrapper autour de **libcurl** fournissant :

- `http_get(url, headers, count)` → corps de la réponse + code HTTP
- `http_head(url)` → code HTTP uniquement (sans télécharger le corps)
- `http_response_free(resp)` → libération mémoire

Paramètres libcurl configurés :
- `CURLOPT_TIMEOUT` : 12 secondes
- `CURLOPT_FOLLOWLOCATION` : suit les redirections
- `CURLOPT_SSL_VERIFYPEER/HOST` : SSL activé
- `CURLOPT_USERAGENT` : `Mozilla/5.0 GhostTracker/1.0`

---

### `utils.c` — Utilitaires

| Fonction | Description |
|---|---|
| `print_section(title)` | Affiche un titre de section avec séparateurs |
| `extract_json_value(json, key)` | Parser JSON léger sans dépendance externe |
| `save_to_file(file, section, target, data)` | Sauvegarde horodatée en fichier texte |
| `url_encode(str)` | Encodage URL (%XX) |
| `get_timestamp(buf, len)` | Horodatage lisible (`YYYY-MM-DD HH:MM:SS`) |
| `is_valid_phone(phone)` | Validation basique d'un numéro |
| `is_valid_email(email)` | Validation basique d'une adresse e-mail |

---

## 📸 Exemples de sorties

### Recherche téléphone

```
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
  ◈  PHONE LOOKUP
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

  Cible : +261340000000

[*] Interrogation de l'API NumVerify...
  [+] Valide              : true
  [+] Numéro E164         : 261340000000
  [+] Format international: +261 34 00 000 00
  [+] Pays                : Madagascar
  [+] Code pays (ISO)     : MG
  [+] Localisation        : Antananarivo
  [+] Opérateur           : Telma Mobile
  [+] Type de ligne       : mobile

[*] Liens de recherche sur plateformes publiques :
  ➤ WhatsApp   : https://wa.me/261340000000
  ➤ Telegram   : https://t.me/+261340000000
  ➤ Truecaller : https://www.truecaller.com/search/in/261340000000
```

### Recherche username

```
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
  ◈  USERNAME LOOKUP
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

  Cible : ghostrunner

[*] Vérification sur 30 plateforme(s) en parallèle...

  [✔] GitHub             : https://github.com/ghostrunner
  [✔] Reddit             : https://www.reddit.com/user/ghostrunner
  [✔] Twitter/X          : https://twitter.com/ghostrunner
  [✔] Dev.to             : https://dev.to/ghostrunner
  [✔] HackerNews         : https://news.ycombinator.com/user?id=ghostrunner

  ══ 5 compte(s) trouvé(s) sur 30 plateforme(s) ══

  ── Détails GitHub ──
  [+] Nom complet  : Ghost Runner
  [+] Bio          : Security researcher | CTF player
  [+] Localisation : Antananarivo, Madagascar
  [+] Abonnés      : 142
  [+] Dépôts pub.  : 23
  [+] Créé le      : 2020-03-15T08:22:11Z
```

---

## ⚖️ Cadre légal et éthique

> **GhostTracker est un outil à double tranchant.** Son utilisation est soumise aux lois en vigueur dans votre pays.

### ✅ Usages légaux et autorisés
- Recherche sur ses **propres comptes** et données
- Tests dans le cadre d'une **mission de pentest** avec contrat signé
- **Bug bounty** sur des programmes officiels (HackerOne, BugCrowd)
- Travaux académiques de recherche en cybersécurité
- Formations et CTF (Capture The Flag)

### ❌ Usages interdits
- Collecte d'informations sur une personne **sans son consentement**
- Harcèlement, stalking ou surveillance non autorisée
- Utilisation des données collectées à des fins malveillantes
- Contournement de mesures de sécurité d'un système tiers

### 📜 Références légales
- **Madagascar** : Loi n°2014-006 relative à la lutte contre la cybercriminalité
- **France / UE** : RGPD (Règlement Général sur la Protection des Données), Art. 226-1 CP
- **International** : Convention de Budapest sur la cybercriminalité

> L'auteur (**GhostRunner**) décline toute responsabilité en cas d'utilisation illégale ou non éthique de cet outil.

---

## 🗺 Feuille de route

- [x] Module téléphone (NumVerify)
- [x] Module e-mail (HIBP + Hunter.io)
- [x] Module username (30+ plateformes, multithreading)
- [x] Sauvegarde des résultats
- [ ] Export JSON et HTML des rapports
- [ ] Support proxy SOCKS5 / Tor pour l'anonymisation
- [ ] Module IP (géolocalisation, ASN, réputation)
- [ ] Module nom complet (recherche croisée)
- [ ] Interface TUI (ncurses)
- [ ] Packaging Debian (.deb)

---

## 📄 Licence

Ce projet est distribué sous licence **MIT**.  
Voir le fichier `LICENSE` pour plus de détails.

---

<div align="center">

**Développé avec ❤️ par GhostRunner**  
*Master II Cybersécurité — Projet OSINT*

</div>
