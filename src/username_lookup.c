#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "username_lookup.h"
#include "http_client.h"
#include "utils.h"

/* ─────────────────────────────────────────────
 * Structure pour chaque plateforme
 * ───────────────────────────────────────────── */
typedef struct {
    const char *name;
    const char *url_template; /* %s = username */
    long        found_code;   /* code HTTP = "compte trouvé" */
} Platform;

/* ─────────────────────────────────────────────
 * Liste des plateformes vérifiées (inspiré de Sherlock)
 * ───────────────────────────────────────────── */
static Platform platforms[] = {
    /* Développement */
    { "GitHub",         "https://github.com/%s",                         200 },
    { "GitLab",         "https://gitlab.com/%s",                         200 },
    { "SourceForge",    "https://sourceforge.net/u/%s/profile",          200 },
    { "HackerOne",      "https://hackerone.com/%s",                      200 },
    { "BugCrowd",       "https://bugcrowd.com/%s",                       200 },
    { "Dev.to",         "https://dev.to/%s",                             200 },
    { "Medium",         "https://medium.com/@%s",                        200 },
    { "Hashnode",       "https://hashnode.com/@%s",                      200 },
    /* Réseaux sociaux */
    { "Twitter/X",      "https://twitter.com/%s",                        200 },
    { "Instagram",      "https://www.instagram.com/%s",                  200 },
    { "TikTok",         "https://www.tiktok.com/@%s",                    200 },
    { "Pinterest",      "https://www.pinterest.com/%s",                  200 },
    { "Tumblr",         "https://%s.tumblr.com",                         200 },
    { "Reddit",         "https://www.reddit.com/user/%s",                200 },
    { "Mastodon",       "https://mastodon.social/@%s",                   200 },
    /* Streaming / Jeux */
    { "Twitch",         "https://www.twitch.tv/%s",                      200 },
    { "YouTube",        "https://www.youtube.com/@%s",                   200 },
    { "SoundCloud",     "https://soundcloud.com/%s",                     200 },
    { "Spotify",        "https://open.spotify.com/user/%s",              200 },
    { "Steam",          "https://steamcommunity.com/id/%s",              200 },
    { "Xbox",           "https://xboxgamertag.com/search/%s",            200 },
    /* Professionnels */
    { "LinkedIn",       "https://www.linkedin.com/in/%s",                200 },
    { "AngelList",      "https://angel.co/u/%s",                         200 },
    /* Divers */
    { "Pastebin",       "https://pastebin.com/u/%s",                     200 },
    { "Keybase",        "https://keybase.io/%s",                         200 },
    { "HackerNews",     "https://news.ycombinator.com/user?id=%s",       200 },
    { "About.me",       "https://about.me/%s",                           200 },
    { "Gravatar",       "https://www.gravatar.com/%s",                   200 },
    { "Flickr",         "https://www.flickr.com/people/%s",              200 },
    { "Vimeo",          "https://vimeo.com/%s",                          200 },
    { NULL, NULL, 0 }
};

/* ─────────────────────────────────────────────
 * Structure pour le threading
 * ───────────────────────────────────────────── */
typedef struct {
    const Platform *plat;
    char            username[128];
    int             found;    /* 1 si trouvé */
    char            url[512]; /* URL construite */
} ThreadArg;

static pthread_mutex_t print_mutex = PTHREAD_MUTEX_INITIALIZER;

static void *check_platform(void *arg) {
    ThreadArg *a = (ThreadArg *)arg;

    char url[512];
    snprintf(url, sizeof(url), a->plat->url_template, a->username);
    strncpy(a->url, url, sizeof(a->url) - 1);

    long code = http_head(url);
    a->found  = (code == a->plat->found_code) ? 1 : 0;

    pthread_mutex_lock(&print_mutex);
    if (a->found) {
        printf("  " COLOR_GREEN "[✔] %-18s" COLOR_RESET " : %s\n",
               a->plat->name, url);
    }
    pthread_mutex_unlock(&print_mutex);

    return NULL;
}

/* ─────────────────────────────────────────────
 * Recherche du username via l'API GitHub
 * (informations publiques, sans clé API)
 * ───────────────────────────────────────────── */
static void github_detail(const char *username, const char *output,
                          int verbose) {
    LOG_INFO("Récupération du profil GitHub...");

    char url[256];
    snprintf(url, sizeof(url),
             "https://api.github.com/users/%s", username);

    const char *headers[] = {
        "Accept: application/vnd.github+json",
        NULL
    };

    HttpResponse resp = http_get(url, headers, 1);

    if (!resp.data || resp.http_code != 200) {
        LOG_VERBOSE(verbose, "GitHub : utilisateur non trouvé (HTTP %ld).",
                    resp.http_code);
        http_response_free(&resp);
        return;
    }

    LOG_VERBOSE(verbose, "Réponse GitHub : %s", resp.data);

    char *name       = extract_json_value(resp.data, "name");
    char *bio        = extract_json_value(resp.data, "bio");
    char *location   = extract_json_value(resp.data, "location");
    char *company    = extract_json_value(resp.data, "company");
    char *blog       = extract_json_value(resp.data, "blog");
    char *email_gh   = extract_json_value(resp.data, "email");
    char *followers  = extract_json_value(resp.data, "followers");
    char *following  = extract_json_value(resp.data, "following");
    char *repos      = extract_json_value(resp.data, "public_repos");
    char *created    = extract_json_value(resp.data, "created_at");

    printf(COLOR_CYAN "\n  ── Détails GitHub ──\n" COLOR_RESET);
    printf(COLOR_GREEN "  [+] Nom complet  : " COLOR_RESET "%s\n",
           name      ? name      : "N/A");
    printf(COLOR_GREEN "  [+] Bio          : " COLOR_RESET "%s\n",
           bio       ? bio       : "N/A");
    printf(COLOR_GREEN "  [+] Localisation : " COLOR_RESET "%s\n",
           location  ? location  : "N/A");
    printf(COLOR_GREEN "  [+] Entreprise   : " COLOR_RESET "%s\n",
           company   ? company   : "N/A");
    printf(COLOR_GREEN "  [+] Blog/Site    : " COLOR_RESET "%s\n",
           blog      ? blog      : "N/A");
    printf(COLOR_GREEN "  [+] E-mail       : " COLOR_RESET "%s\n",
           email_gh  ? email_gh  : "N/A");
    printf(COLOR_GREEN "  [+] Abonnés      : " COLOR_RESET "%s\n",
           followers ? followers : "N/A");
    printf(COLOR_GREEN "  [+] Abonnements  : " COLOR_RESET "%s\n",
           following ? following : "N/A");
    printf(COLOR_GREEN "  [+] Dépôts pub.  : " COLOR_RESET "%s\n",
           repos     ? repos     : "N/A");
    printf(COLOR_GREEN "  [+] Créé le      : " COLOR_RESET "%s\n",
           created   ? created   : "N/A");

    if (output)
        save_to_file(output, "USERNAME_GITHUB", username, resp.data);

    free(name); free(bio); free(location); free(company);
    free(blog); free(email_gh); free(followers); free(following);
    free(repos); free(created);
    http_response_free(&resp);
}

/* ─────────────────────────────────────────────
 * Point d'entrée principal du module
 * ───────────────────────────────────────────── */
void username_lookup(const char *username, const char *output, int verbose) {
    print_section("USERNAME LOOKUP");
    printf(COLOR_YELLOW "  Cible : %s\n\n" COLOR_RESET, username);

    /* Compte les plateformes */
    int count = 0;
    while (platforms[count].name) count++;

    LOG_INFO("Vérification sur %d plateforme(s) en parallèle...\n", count);

    /* Alloue les arguments pour chaque thread */
    ThreadArg  *args    = calloc((size_t)count, sizeof(ThreadArg));
    pthread_t  *threads = calloc((size_t)count, sizeof(pthread_t));

    if (!args || !threads) {
        LOG_ERROR("Mémoire insuffisante pour le threading.");
        free(args); free(threads);
        return;
    }

    /* Lance les threads */
    for (int i = 0; i < count; i++) {
        args[i].plat  = &platforms[i];
        args[i].found = 0;
        strncpy(args[i].username, username, sizeof(args[i].username) - 1);
        pthread_create(&threads[i], NULL, check_platform, &args[i]);
    }

    /* Attend la fin de tous les threads */
    int found_total = 0;
    for (int i = 0; i < count; i++) {
        pthread_join(threads[i], NULL);
        if (args[i].found) found_total++;
    }

    printf("\n");
    printf(COLOR_CYAN "  ══ %d compte(s) trouvé(s) sur %d plateforme(s) ══\n"
           COLOR_RESET, found_total, count);

    /* Enrichissement via GitHub si compte trouvé */
    for (int i = 0; i < count; i++) {
        if (args[i].found &&
            strcmp(platforms[i].name, "GitHub") == 0) {
            github_detail(username, output, verbose);
            break;
        }
    }

    free(args);
    free(threads);
    printf("\n");
}
