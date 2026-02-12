# ==============================
# Configuration
# ==============================

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
SRC_DIR = src
BIN_DIR = bin

# ==============================
# Création du dossier bin
# ==============================

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# ==============================
# Compilation individuelle
# ==============================

# Exemple : make algo1
%: $(SRC_DIR)/%.c | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $(BIN_DIR)/$@ $<

# ==============================
# Nettoyage
# ==============================

clean:
	rm -rf $(BIN_DIR)
