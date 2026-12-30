#define MAX_COMMAND_LENGTH 2048
#define MAX_ARGS 10

typedef struct {
    int argc;
    char *argv[MAX_ARGS];
} Commande;

void lancerTerminal();