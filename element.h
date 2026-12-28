#define MAX_FILENAME_LENGTH 255
#define MAX_PATH_LENGTH 1023

typedef struct {
  char nom[MAX_FILENAME_LENGTH];
  char chemin[MAX_PATH_LENGTH];
  char type;
  long long taille;
} Element;

typedef struct Cellule {
  Element element;
  Cellule *suiv;
} cel;