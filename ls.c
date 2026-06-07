#include <stdio.h>
#include <dirent.h>

int main(int argc, char *argv[]) {
    // Utilise le dossier actuel "." si aucun argument n'est donné
    const char *path = (argc > 1) ? argv[1] : ".";
    
    DIR *dir = opendir(path);
    if (dir == NULL) {
        printf("Impossible d'ouvrir le dossier\n");
        return 1;
    }

    struct dirent *entry;
    printf("Contenu de %s :\n", path);

    // Boucle pour lire chaque élément du dossier
    while ((entry = readdir(dir)) != NULL) {
        // On affiche seulement les fichiers qui ne commencent pas par '.'
        if (entry->d_name[0] != '.') {
            printf("%s\n", entry->d_name);
        }
    }

    closedir(dir);
    return 0;
}