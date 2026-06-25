#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "phone_lookup.h"
#include "email_lookup.h"
#include "username_lookup.h"
#include "utils.h"

#define GT_VERSION "1.0.0"
#define GT_AUTHOR  "GhostRunner"

/* ─────────────────────────────────────────────
 * Bannière ASCII Art
 * ───────────────────────────────────────────── */
static void print_banner(void) {
    printf(COLOR_CYAN);
    printf("  ██████╗ ██╗  ██╗ ██████╗ ███████╗████████╗\n");
    printf(" ██╔════╝ ██║  ██║██╔═══██╗██╔════╝╚══██╔══╝\n");
    printf(" ██║  ███╗███████║██║   ██║███████╗   ██║   \n");
    printf(" ██║   ██║██╔══██║██║   ██║╚════██║   ██║   \n");
    printf(" ╚██████╔╝██║  ██║╚██████╔╝███████║   ██║   \n");
    printf("  ╚═════╝ ╚═╝  ╚═╝ ╚═════╝ ╚══════╝   ╚═╝  \n");
    printf(COLOR_YELLOW);
    printf("  ████████╗██████╗  █████╗  ██████╗██╗  ██╗███████╗██████╗ \n");
    printf("  ╚══██╔══╝██╔══██╗██╔══██╗██╔════╝██║ ██╔╝██╔════╝██╔══██╗\n");
    printf("     ██║   ██████╔╝███████║██║     █████╔╝ █████╗  ██████╔╝\n");
    printf("     ██║   ██╔══██╗██╔══██║██║     ██╔═██╗ ██╔══╝  ██╔══██╗\n");
    printf("     ██║   ██║  ██║██║  ██║╚██████╗██║  ██╗███████╗██║  ██║\n");
    printf("     ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝\n");
    printf(COLOR_RESET);
    printf(COLOR_GREEN
           "  ┌─────────────────────────────────────────────────────────┐\n"
           "  │  Version : %-10s  Auteur : %-22s│\n"
           "  │  Type    : OSINT Tool     Usage : Ethical Hacking Only  │\n"
           "  └─────────────────────────────────────────────────────────┘\n"
           COLOR_RESET,
           GT_VERSION, GT_AUTHOR);
    printf("\n");
    printf(COLOR_RED
           "  [!] Cet outil est destiné UNIQUEMENT à un usage légal et éthique.\n"
           "  [!] Toute utilisation non autorisée est illégale et punissable.\n"
           COLOR_RESET "\n");
}

/* ─────────────────────────────────────────────
 * Aide en ligne de commande
 * ───────────────────────────────────────────── */
static void print_help(const char *prog) {
    printf("Usage: %s [OPTIONS]\n\n", prog);
    printf("  " COLOR_CYAN "-p <phone>    " COLOR_RESET
           "Recherche par numéro de téléphone (ex: +261340000000)\n");
    printf("  " COLOR_CYAN "-e <email>    " COLOR_RESET
           "Recherche par adresse e-mail\n");
    printf("  " COLOR_CYAN "-u <username> " COLOR_RESET
           "Recherche par nom d'utilisateur\n");
    printf("  " COLOR_CYAN "-o <file>     " COLOR_RESET
           "Sauvegarder les résultats dans un fichier\n");
    printf("  " COLOR_CYAN "-v            " COLOR_RESET
           "Mode verbeux (affiche les réponses brutes)\n");
    printf("  " COLOR_CYAN "-h            " COLOR_RESET
           "Afficher cette aide\n\n");
    printf("Exemples :\n");
    printf("  %s -p +261340000000\n", prog);
    printf("  %s -e user@example.com -o rapport.txt\n", prog);
    printf("  %s -u ghostrunner -v\n", prog);
    printf("  %s -p +33612345678 -e test@mail.com -u admin\n\n", prog);
}

/* ─────────────────────────────────────────────
 * Point d'entrée
 * ───────────────────────────────────────────── */
int main(int argc, char *argv[]) {
    print_banner();

    if (argc < 2) {
        print_help(argv[0]);
        return EXIT_FAILURE;
    }

    const char *phone    = NULL;
    const char *email    = NULL;
    const char *username = NULL;
    const char *output   = NULL;
    int         verbose  = 0;

    /* Parsing des arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-p") == 0 && i + 1 < argc)
            phone    = argv[++i];
        else if (strcmp(argv[i], "-e") == 0 && i + 1 < argc)
            email    = argv[++i];
        else if (strcmp(argv[i], "-u") == 0 && i + 1 < argc)
            username = argv[++i];
        else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc)
            output   = argv[++i];
        else if (strcmp(argv[i], "-v") == 0)
            verbose  = 1;
        else if (strcmp(argv[i], "-h") == 0) {
            print_help(argv[0]);
            return EXIT_SUCCESS;
        } else {
            fprintf(stderr, COLOR_RED
                    "[-] Option inconnue : %s\n" COLOR_RESET, argv[i]);
            print_help(argv[0]);
            return EXIT_FAILURE;
        }
    }

    /* Au moins une cible est requise */
    if (!phone && !email && !username) {
        LOG_ERROR("Aucune cible spécifiée. Utilisez -p, -e ou -u.");
        print_help(argv[0]);
        return EXIT_FAILURE;
    }

    /* Horodatage de début */
    char ts[64];
    get_timestamp(ts, sizeof(ts));
    printf(COLOR_MAGENTA "  [*] Analyse démarrée le : %s\n\n"
           COLOR_RESET, ts);

    /* Exécution des modules */
    if (phone)    phone_lookup(phone,       output, verbose);
    if (email)    email_lookup(email,       output, verbose);
    if (username) username_lookup(username, output, verbose);

    /* Horodatage de fin */
    get_timestamp(ts, sizeof(ts));
    print_separator();
    printf(COLOR_MAGENTA "  [*] Analyse terminée le  : %s\n"
           COLOR_RESET, ts);
    print_separator();
    printf("\n");

    return EXIT_SUCCESS;
}
