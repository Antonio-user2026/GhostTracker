#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include "http_client.h"

/* ─────────────────────────────────────────────
 * Callback interne : accumule les données reçues
 * ───────────────────────────────────────────── */
static size_t write_callback(void *contents, size_t size,
                             size_t nmemb, void *userp) {
    size_t total = size * nmemb;
    HttpResponse *res = (HttpResponse *)userp;

    char *ptr = realloc(res->data, res->size + total + 1);
    if (!ptr) return 0;

    res->data = ptr;
    memcpy(&res->data[res->size], contents, total);
    res->size += total;
    res->data[res->size] = '\0';
    return total;
}

/* ─────────────────────────────────────────────
 * Requête GET — retourne corps + code HTTP
 * headers[] : tableau de chaînes "Key: Value", terminé par NULL
 * ───────────────────────────────────────────── */
HttpResponse http_get(const char *url, const char *headers[],
                      int header_count) {
    HttpResponse response = {NULL, 0, 0};
    CURL *curl = curl_easy_init();
    if (!curl) return response;

    response.data = malloc(1);
    if (!response.data) {
        curl_easy_cleanup(curl);
        return response;
    }
    response.data[0] = '\0';

    struct curl_slist *chunk = NULL;
    for (int i = 0; i < header_count && headers && headers[i]; i++)
        chunk = curl_slist_append(chunk, headers[i]);

    curl_easy_setopt(curl, CURLOPT_URL,           url);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER,    chunk);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA,     (void *)&response);
    curl_easy_setopt(curl, CURLOPT_USERAGENT,
                     "Mozilla/5.0 GhostTracker/1.0");
    curl_easy_setopt(curl, CURLOPT_TIMEOUT,       12L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);

    curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response.http_code);

    if (chunk) curl_slist_free_all(chunk);
    curl_easy_cleanup(curl);
    return response;
}

/* ─────────────────────────────────────────────
 * Requête HEAD — retourne uniquement le code HTTP
 * (utilisé pour vérifier l'existence d'un profil)
 * ───────────────────────────────────────────── */
long http_head(const char *url) {
    CURL *curl = curl_easy_init();
    if (!curl) return 0;

    long code = 0;
    curl_easy_setopt(curl, CURLOPT_URL,            url);
    curl_easy_setopt(curl, CURLOPT_NOBODY,         1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT,        8L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT,
                     "Mozilla/5.0 GhostTracker/1.0");
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);

    curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &code);
    curl_easy_cleanup(curl);
    return code;
}

/* ─────────────────────────────────────────────
 * Libère la mémoire d'une HttpResponse
 * ───────────────────────────────────────────── */
void http_response_free(HttpResponse *res) {
    if (res && res->data) {
        free(res->data);
        res->data = NULL;
        res->size = 0;
        res->http_code = 0;
    }
}
