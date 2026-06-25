#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Couleurs ANSI */
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[1;31m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_BLUE    "\033[1;34m"
#define COLOR_MAGENTA "\033[1;35m"
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_WHITE   "\033[1;37m"

/* Macros de logging
 * ##__VA_ARGS__ (extension GCC/Clang) permet l'appel sans arg
 * supplémentaire : LOG_INFO("message simple") compile sans warning. */
#define LOG_INFO(fmt, ...)    printf(COLOR_CYAN    "[*] " fmt COLOR_RESET "\n", ##__VA_ARGS__)
#define LOG_SUCCESS(fmt, ...) printf(COLOR_GREEN   "[+] " fmt COLOR_RESET "\n", ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...)   printf(COLOR_RED     "[-] " fmt COLOR_RESET "\n", ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)    printf(COLOR_YELLOW  "[!] " fmt COLOR_RESET "\n", ##__VA_ARGS__)
#define LOG_VERBOSE(v, fmt, ...) \
    do { if(v) printf(COLOR_MAGENTA "[D] " fmt COLOR_RESET "\n", ##__VA_ARGS__); } while(0)

/* Fonctions utilitaires */
void  print_section(const char *title);
void  print_separator(void);
char *extract_json_value(const char *json, const char *key);
int   save_to_file(const char *filename, const char *section,
                   const char *target, const char *data);
char *url_encode(const char *str);
void  get_timestamp(char *buf, size_t len);
int   is_valid_phone(const char *phone);
int   is_valid_email(const char *email);

#endif /* UTILS_H */
