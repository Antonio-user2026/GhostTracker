#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "email_lookup.h"
#include "http_client.h"
#include "utils.h"

/* Déclarations anticipées (forward declarations) */
static void hibp_lookup(const char *email, const char *output, int verbose);
static void hunter_lookup(const char *email, const char *output, int verbose);
static void gravatar_lookup(const char *email, int verbose);
static void social_search(const char *email);

/* ─────────────────────────────────────────────
 * Vérifie si l'e-mail figure dans des fuites de données
 * via l'API HaveIBeenPwned (HIBP)
 * Clé API : https://haveibeenpwned.com/API/Key
 * ───────────────────────────────────────────── */

/*
static void hibp_lookup(const char *email, const char *output, int verbose) {
    // !! Remplace par ta propre clé API HIBP !!
    const char *api_key = "VOTRE_CLE_HIBP_ICI";

    LOG_INFO("Vérification des fuites de données (HaveIBeenPwned)...");

    char url[512];
    snprintf(url, sizeof(url),
             "https://haveibeenpwned.com/api/v3/breachedaccount/%s"
             "?truncateResponse=false",
             email);

    // Construction dynamique du header d'autorisation
    char auth_header[256];
    snprintf(auth_header, sizeof(auth_header),
             "hibp-api-key: %s", api_key);
    const char *dyn_headers[] = {
        auth_header,
        "User-Agent: GhostTracker-OSINT/1.0",
        NULL
    };

    HttpResponse resp = http_get(url, dyn_headers, 2);

    if (resp.http_code == 404) {
        LOG_SUCCESS("Aucune fuite connue pour cet e-mail. (HIBP)");
        http_response_free(&resp);
        return;
    }

    if (resp.http_code == 401) {
        LOG_WARN("Clé API HIBP invalide ou manquante.");
        http_response_free(&resp);
        return;
    }

    if (resp.http_code == 200 && resp.data) {
        LOG_VERBOSE(verbose, "Réponse brute HIBP : %s", resp.data);

        // Compte le nombre de fuites (occurrences de "Name":)
        int count = 0;
        const char *pos = resp.data;
        while ((pos = strstr(pos, "\"Name\"")) != NULL) {
            count++;
            pos++;
        }

        printf(COLOR_RED "  [!] %d fuite(s) de données trouvée(s) !\n"
               COLOR_RESET, count);

        // Extrait et affiche le nom de chaque fuite
        pos = resp.data;
        int idx = 1;
        while ((pos = strstr(pos, "\"Name\"")) != NULL) {
            pos += 7; // saute "Name":
            while (*pos == ':' || *pos == ' ' || *pos == '"') pos++;
            char *end = strchr(pos, '"');
            if (!end) break;
            char name[128] = {0};
            size_t len = (size_t)(end - pos);
            if (len >= sizeof(name)) len = sizeof(name) - 1;
            strncpy(name, pos, len);
            printf("  " COLOR_RED "[%d]" COLOR_RESET
                   " Fuite : %s\n", idx++, name);
            pos = end + 1;
        }

        if (output)
            save_to_file(output, "EMAIL_HIBP", email, resp.data);
    } else {
        LOG_ERROR("Erreur API HIBP (HTTP %ld).", resp.http_code);
    }

    http_response_free(&resp);
}

*/

/* ─────────────────────────────────────────────
 * Recherche la présence de l'e-mail via Hunter.io
 * API gratuite : 25 req/mois sur https://hunter.io
 * ───────────────────────────────────────────── */
static void hunter_lookup(const char *email, const char *output, int verbose) {
    /* !! Remplace par ta propre clé API Hunter.io !! */
    const char *api_key = "4b9f65fbc54aee390c70db85af5a9cb17fcd08ea";

    LOG_INFO("Vérification de l'e-mail via Hunter.io...");

    char url[512];
    snprintf(url, sizeof(url),
             "https://api.hunter.io/v2/email-verifier"
             "?email=%s&api_key=%s",
             email, api_key);

    HttpResponse resp = http_get(url, NULL, 0);
    if (!resp.data || resp.http_code == 0) {
        LOG_ERROR("Impossible de joindre Hunter.io.");
        return;
    }

    LOG_VERBOSE(verbose, "Réponse brute Hunter.io : %s", resp.data);

    char *status      = extract_json_value(resp.data, "status");
    char *score_str   = extract_json_value(resp.data, "score");
    char *regexp      = extract_json_value(resp.data, "regexp");
    char *gibberish   = extract_json_value(resp.data, "gibberish");
    char *disposable  = extract_json_value(resp.data, "disposable");
    char *webmail     = extract_json_value(resp.data, "webmail");
    char *mx_records  = extract_json_value(resp.data, "mx_records");
    char *smtp_server = extract_json_value(resp.data, "smtp_server");

    printf(COLOR_GREEN "  [+] Statut           : " COLOR_RESET "%s\n",
           status      ? status      : "N/A");
    printf(COLOR_GREEN "  [+] Score            : " COLOR_RESET "%s/100\n",
           score_str   ? score_str   : "N/A");
    printf(COLOR_GREEN "  [+] Format valide    : " COLOR_RESET "%s\n",
           regexp      ? regexp      : "N/A");
    printf(COLOR_GREEN "  [+] Adresse jetable  : " COLOR_RESET "%s\n",
           disposable  ? disposable  : "N/A");
    printf(COLOR_GREEN "  [+] Webmail          : " COLOR_RESET "%s\n",
           webmail     ? webmail     : "N/A");
    printf(COLOR_GREEN "  [+] Enreg. MX        : " COLOR_RESET "%s\n",
           mx_records  ? mx_records  : "N/A");
    printf(COLOR_GREEN "  [+] Serveur SMTP     : " COLOR_RESET "%s\n",
           smtp_server ? smtp_server : "N/A");
    printf(COLOR_GREEN "  [+] Gibberish        : " COLOR_RESET "%s\n",
           gibberish   ? gibberish   : "N/A");

    if (output)
        save_to_file(output, "EMAIL_HUNTER", email, resp.data);

    free(status); free(score_str); free(regexp); free(gibberish);
    free(disposable); free(webmail); free(mx_records); free(smtp_server);
    http_response_free(&resp);
}

/* ─────────────────────────────────────────────
 * Vérifie l'existence d'un avatar Gravatar
 * (service public, aucune clé requise)
 * ───────────────────────────────────────────── */
static void gravatar_lookup(const char *email, int verbose) {
    LOG_INFO("Vérification Gravatar...");

    /* Gravatar utilise le MD5 de l'e-mail — ici on affiche juste le lien */
    printf("  " COLOR_CYAN "➤ Gravatar : " COLOR_RESET
           "https://www.gravatar.com/avatar/?d=404"
           "  (vérifier manuellement)\n");
    printf("  " COLOR_CYAN "➤ Profil   : " COLOR_RESET
           "https://www.gravatar.com/%s\n", email);
    (void)verbose;
}

/* ─────────────────────────────────────────────
 * Liens de recherche manuels sur les réseaux sociaux
 * ───────────────────────────────────────────── */
static void social_search(const char *email) {
    LOG_INFO("Liens de recherche sur réseaux sociaux :");
    char *enc = url_encode(email);
    if (!enc) return;

    printf("  " COLOR_CYAN "➤ Google      : " COLOR_RESET
           "https://www.google.com/search?q=%s\n", enc);
    printf("  " COLOR_CYAN "➤ LinkedIn    : " COLOR_RESET
           "https://www.linkedin.com/search/results/all/?keywords=%s\n", enc);
    printf("  " COLOR_CYAN "➤ Facebook    : " COLOR_RESET
           "https://www.facebook.com/search/top?q=%s\n", enc);
    printf("  " COLOR_CYAN "➤ Twitter/X   : " COLOR_RESET
           "https://twitter.com/search?q=%s\n", enc);
    free(enc);
}

/* ─────────────────────────────────────────────
 * Point d'entrée principal du module
 * ───────────────────────────────────────────── */
void email_lookup(const char *email, const char *output, int verbose) {
    print_section("EMAIL LOOKUP");
    printf(COLOR_YELLOW "  Cible : %s\n" COLOR_RESET, email);

    if (!is_valid_email(email)) {
        LOG_ERROR("Adresse e-mail invalide.");
        return;
    }

    printf("\n");
    // hibp_lookup(email, output, verbose);
    printf("\n");
    hunter_lookup(email, output, verbose);
    printf("\n");
    gravatar_lookup(email, verbose);
    printf("\n");
    social_search(email);
    printf("\n");
}
