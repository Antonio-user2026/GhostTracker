#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include <stddef.h>

typedef struct {
    char  *data;
    size_t size;
    long   http_code;
} HttpResponse;

HttpResponse http_get(const char *url, const char *headers[],
                      int header_count);
long         http_head(const char *url);
void         http_response_free(HttpResponse *res);

#endif /* HTTP_CLIENT_H */
