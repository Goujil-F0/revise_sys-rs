#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#define MAX 100

typedef struct Node{
    char nom[MAX];
    struct Node *suivant;
}Node;

Node *ajouter(Node *tete, char n[]){
    Node *nouveau=malloc(sizeof(Node));
    strcpy(nouveau->nom,n);
    nouveau->suivant=tete;
    return nouveau;
}

void afficher(Node *tete){
    while(tete!=NULL){
        printf("-%s\n",tete->nom);
        tete=tete->suivant;
    }
}

void executer(Node *tete){
    while(tete!=NULL){
        if(fork()==0){
            execlp(tete->nom, tete->nom, NULL);
            perror("erreur");
            exit(1);
        }
        tete=tete->suivant;
    }
    while(wait(NULL)>0);
}

int main(){
    Node *liste=NULL;
    int n;
    char nom[MAX];

    printf("Combien d'app?");
    scanf("%d", &n);

    for(int i=0;i<n;i++){
        printf("Nom %d:", i+1);
        scanf("%s", &nom);
        liste=ajouter(liste, nom);

        afficher(liste);
        printf("\n lancement..");
        executer(liste);

        printf("\n tout est termine,\n");
        return 0;
    }
}

























// #define MAX 100

// // 1. Structure simplifiée
// typedef struct Node {
//     char nom[MAX];
//     struct Node *suivant;
// } Node;

// // 2. Ajout simplifié (on ajoute au début de la liste : c'est plus court)
// Node* ajouter(Node *tete, char n[]) {
//     Node *nouveau = malloc(sizeof(Node));
//     strcpy(nouveau->nom, n);
//     nouveau->suivant = tete; // Le nouveau devient la tête
//     return nouveau;
// }

// // 3. Affichage simple
// void afficher(Node *tete) {
//     printf("\nApplications a lancer :\n");
//     while (tete != NULL) {
//         printf("- %s\n", tete->nom);
//         tete = tete->suivant;
//     }
// }

// // 4. Exécution (le cœur du programme)
// void executer(Node *tete) {
//     while (tete != NULL) {
//         if (fork() == 0) { // Processus FILS
//             execlp(tete->nom, tete->nom, NULL);
//             perror("Erreur"); // S'affiche seulement si execlp échoue
//             exit(1);
//         } 
//         tete = tete->suivant; // Le PÈRE passe au programme suivant
//     }
//     while (wait(NULL) > 0); // Le PÈRE attend que TOUS les fils finissent
// }

// int main() {
//     Node *liste = NULL;
//     int n;
//     char nom[MAX];

//     printf("Combien d'applications ? ");
//     scanf("%d", &n);

//     for (int i = 0; i < n; i++) {
//         printf("Nom %d : ", i + 1);
//         scanf("%s", nom);
//         liste = ajouter(liste, nom);
//     }

//     afficher(liste);
//     printf("\nLancement...\n");
//     executer(liste);

//     printf("\nTout est termine.\n");
//     return 0;
// }