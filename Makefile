# ═══════════════════════════════════════════════
#  GhostTracker — Makefile
#  Auteur : GhostRunner
# ═══════════════════════════════════════════════

CC      = gcc
CFLAGS  = -Wall -Wextra -std=gnu11 -Iinclude
LDFLAGS = -lcurl -lpthread
DBGFLAGS= -g -DDEBUG -fsanitize=address

SRC_DIR = src
OBJ_DIR = obj
BIN     = ghosttracker

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# ─── Cible par défaut ───────────────────────────
all: $(OBJ_DIR) $(BIN)
	@echo ""
	@echo "  ✔  Build réussi → ./$(BIN)"
	@echo ""

# ─── Création du dossier obj ────────────────────
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# ─── Compilation des sources ────────────────────
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "  [CC] $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# ─── Édition des liens ──────────────────────────
$(BIN): $(OBJS)
	@echo "  [LD] $(BIN)"
	@$(CC) $(OBJS) -o $(BIN) $(LDFLAGS)

# ─── Mode debug (ASan + symboles) ───────────────
debug: CFLAGS  += $(DBGFLAGS)
debug: LDFLAGS += -fsanitize=address
debug: all

# ─── Nettoyage ──────────────────────────────────
clean:
	@rm -rf $(OBJ_DIR) $(BIN)
	@echo "  ✔  Nettoyage terminé."

# ─── Installation système ───────────────────────
install: $(BIN)
	@cp $(BIN) /usr/local/bin/
	@echo "  ✔  Installé dans /usr/local/bin/$(BIN)"

# ─── Désinstallation ────────────────────────────
uninstall:
	@rm -f /usr/local/bin/$(BIN)
	@echo "  ✔  Désinstallé."

# ─── Vérification des dépendances ───────────────
check-deps:
	@echo "[*] Vérification des dépendances..."
	@pkg-config --exists libcurl && echo "  ✔  libcurl trouvée" \
		|| echo "  ✘  libcurl MANQUANTE — sudo apt install libcurl4-openssl-dev"
	@echo "  ✔  pthread (inclus dans glibc)"

.PHONY: all debug clean install uninstall check-deps
