#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "phone_lookup.h"
#include "http_client.h"
#include "utils.h"

/* ─────────────────────────────────────────────
 * Affiche les liens vers les plateformes qui
 * permettent de rechercher un numéro de téléphone
 * ───────────────────────────────────────────── */
static void check_social_platforms(const char *phone) {
    printf(COLOR_YELLOW "\n[*] Liens de recherche sur plateformes publiques :\n"
           COLOR_RESET);

    /* Supprime le '+' pour certains liens */
    const char *raw = phone;
    if (*raw == '+') raw++;

    printf("  " COLOR_CYAN "➤ WhatsApp   : " COLOR_RESET
           "https://wa.me/%s\n", raw);
    printf("  " COLOR_CYAN "➤ Telegram   : " COLOR_RESET
           "https://t.me/+%s\n", raw);
    printf("  " COLOR_CYAN "➤ Truecaller : " COLOR_RESET
           "https://www.truecaller.com/search/in/%s\n", raw);
    printf("  " COLOR_CYAN "➤ Sync.me    : " COLOR_RESET
           "https://sync.me/search/?q=%s\n", raw);
    printf("  " COLOR_CYAN "➤ Google     : " COLOR_RESET
           "https://www.google.com/search?q=%s\n", phone);
}

/* ─────────────────────────────────────────────
 * Validation et informations via l'API NumVerify
 * Clé gratuite : https://numverify.com (1 000 req/mois)
 * ───────────────────────────────────────────── */
static void numverify_lookup(const char *phone, const char *output,
                             int verbose) {
    /* !! Remplace par ta propre clé API NumVerify !! */
    const char *api_key = "e3f7b2e9feca82098976269dbf5d2465";

    LOG_INFO("Interrogation de l'API NumVerify...");

    char url[512];
    snprintf(url, sizeof(url),
             "http://apilayer.net/api/validate"
             "?access_key=%s&number=%s&country_code=&format=1",
             api_key, phone);

    HttpResponse resp = http_get(url, NULL, 0);

    if (!resp.data || resp.http_code == 0) {
        LOG_ERROR("Impossible de joindre l'API NumVerify.");
        return;
    }

    LOG_VERBOSE(verbose, "Réponse brute : %s", resp.data);

    /* ── Extraction des champs JSON ── */
    char *valid      = extract_json_value(resp.data, "valid");
    char *number     = extract_json_value(resp.data, "number");
    char *local_fmt  = extract_json_value(resp.data, "local_format");
    char *intl_fmt   = extract_json_value(resp.data, "international_format");
    char *country_pr = extract_json_value(resp.data, "country_prefix");
    char *country_cd = extract_json_value(resp.data, "country_code");
    char *country_nm = extract_json_value(resp.data, "country_name");
    char *location   = extract_json_value(resp.data, "location");
    char *carrier    = extract_json_value(resp.data, "carrier");
    char *line_type  = extract_json_value(resp.data, "line_type");

    printf(COLOR_GREEN "  [+] Valide              : " COLOR_RESET "%s\n",
           valid     ? valid     : "N/A");
    printf(COLOR_GREEN "  [+] Numéro E164         : " COLOR_RESET "%s\n",
           number    ? number    : "N/A");
    printf(COLOR_GREEN "  [+] Format local        : " COLOR_RESET "%s\n",
           local_fmt ? local_fmt : "N/A");
    printf(COLOR_GREEN "  [+] Format international: " COLOR_RESET "%s\n",
           intl_fmt  ? intl_fmt  : "N/A");
    printf(COLOR_GREEN "  [+] Préfixe pays        : " COLOR_RESET "%s\n",
           country_pr? country_pr: "N/A");
    printf(COLOR_GREEN "  [+] Code pays (ISO)     : " COLOR_RESET "%s\n",
           country_cd? country_cd: "N/A");
    printf(COLOR_GREEN "  [+] Pays                : " COLOR_RESET "%s\n",
           country_nm? country_nm: "N/A");
    printf(COLOR_GREEN "  [+] Localisation        : " COLOR_RESET "%s\n",
           location  ? location  : "N/A");
    printf(COLOR_GREEN "  [+] Opérateur           : " COLOR_RESET "%s\n",
           carrier   ? carrier   : "N/A");
    printf(COLOR_GREEN "  [+] Type de ligne       : " COLOR_RESET "%s\n",
           line_type ? line_type : "N/A");

    if (output)
        save_to_file(output, "PHONE_NUMVERIFY", phone, resp.data);

    free(valid);  free(number);   free(local_fmt); free(intl_fmt);
    free(country_pr); free(country_cd); free(country_nm);
    free(location); free(carrier); free(line_type);
    http_response_free(&resp);
}

/* ─────────────────────────────────────────────
 * Point d'entrée principal du module
 * ───────────────────────────────────────────── */
void phone_lookup(const char *phone, const char *output, int verbose) {
    print_section("PHONE LOOKUP");
    printf(COLOR_YELLOW "  Cible : %s\n" COLOR_RESET, phone);

    if (!is_valid_phone(phone)) {
        LOG_ERROR("Numéro invalide. Format attendu : +261340000000");
        return;
    }

    numverify_lookup(phone, output, verbose);
    check_social_platforms(phone);

    printf("\n");
}
