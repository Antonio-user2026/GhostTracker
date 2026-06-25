#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "utils.h"

/* ─────────────────────────────────────────────
 * Affiche un séparateur décoratif
 * ───────────────────────────────────────────── */
void print_separator(void) {
    printf(COLOR_BLUE
           "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
           COLOR_RESET "\n");
}

/* ─────────────────────────────────────────────
 * Affiche un titre de section
 * ───────────────────────────────────────────── */
void print_section(const char *title) {
    printf("\n");
    print_separator();
    printf(COLOR_CYAN "  ◈  %s" COLOR_RESET "\n", title);
    print_separator();
    printf("\n");
}

/* ─────────────────────────────────────────────
 * Extrait la valeur d'une clé JSON (chaîne ou bool/nombre)
 * Retourne une chaîne allouée dynamiquement (à libérer)
 * ───────────────────────────────────────────── */
char *extract_json_value(const char *json, const char *key) {
    if (!json || !key) return NULL;

    /* Construit la clé JSON entre guillemets */
    char search_key[256];
    snprintf(search_key, sizeof(search_key), "\"%s\"", key);

    char *pos = strstr(json, search_key);
    if (!pos) return NULL;

    /* Avance après la clé */
    pos += strlen(search_key);

    /* Saute les espaces et le ':' */
    while (*pos == ' ' || *pos == ':' || *pos == '\t') pos++;

    char *result = NULL;

    if (*pos == '"') {
        /* Valeur de type chaîne */
        pos++;
        char *end = strchr(pos, '"');
        if (!end) return NULL;
        size_t len = (size_t)(end - pos);
        result = malloc(len + 1);
        if (!result) return NULL;
        strncpy(result, pos, len);
        result[len] = '\0';
    } else {
        /* Valeur numérique, booléenne ou null */
        char *end = pos;
        while (*end && *end != ',' && *end != '}' && *end != '\n')
            end++;
        size_t len = (size_t)(end - pos);
        result = malloc(len + 1);
        if (!result) return NULL;
        strncpy(result, pos, len);
        result[len] = '\0';
        /* Supprime les espaces de fin */
        while (len > 0 && isspace((unsigned char)result[len - 1])) {
            result[--len] = '\0';
        }
    }
    return result;
}

/* ─────────────────────────────────────────────
 * Sauvegarde les résultats dans un fichier texte
 * ───────────────────────────────────────────── */
int save_to_file(const char *filename, const char *section,
                 const char *target, const char *data) {
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        LOG_ERROR("Impossible d'ouvrir le fichier : %s", filename);
        return -1;
    }

    char ts[64];
    get_timestamp(ts, sizeof(ts));

    fprintf(fp,
            "============================================================\n"
            "  SECTION  : %s\n"
            "  CIBLE    : %s\n"
            "  DATE     : %s\n"
            "============================================================\n"
            "%s\n\n",
            section, target, ts, data ? data : "(aucune donnée)");

    fclose(fp);
    LOG_SUCCESS("Résultats sauvegardés dans : %s", filename);
    return 0;
}

/* ─────────────────────────────────────────────
 * Encode une chaîne au format URL (%XX)
 * ───────────────────────────────────────────── */
char *url_encode(const char *str) {
    if (!str) return NULL;
    size_t len = strlen(str);
    char *encoded = malloc(len * 3 + 1);
    if (!encoded) return NULL;

    size_t j = 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)str[i];
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            encoded[j++] = (char)c;
        } else if (c == ' ') {
            encoded[j++] = '+';
        } else {
            snprintf(&encoded[j], 4, "%%%02X", c);
            j += 3;
        }
    }
    encoded[j] = '\0';
    return encoded;
}

/* ─────────────────────────────────────────────
 * Retourne un horodatage lisible
 * ───────────────────────────────────────────── */
void get_timestamp(char *buf, size_t len) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf, len, "%Y-%m-%d %H:%M:%S", tm_info);
}

/* ─────────────────────────────────────────────
 * Validation basique d'un numéro de téléphone
 * (commence par '+', contient uniquement des chiffres ensuite)
 * ───────────────────────────────────────────── */
int is_valid_phone(const char *phone) {
    if (!phone || strlen(phone) < 7) return 0;
    const char *p = phone;
    if (*p == '+') p++;
    while (*p) {
        if (!isdigit((unsigned char)*p)) return 0;
        p++;
    }
    return 1;
}

/* ─────────────────────────────────────────────
 * Validation basique d'une adresse e-mail
 * ───────────────────────────────────────────── */
int is_valid_email(const char *email) {
    if (!email) return 0;
    const char *at = strchr(email, '@');
    if (!at || at == email) return 0;
    const char *dot = strrchr(at, '.');
    if (!dot || dot == at + 1 || *(dot + 1) == '\0') return 0;
    return 1;
}
