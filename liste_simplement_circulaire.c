#include <stdio.h>
#include <stdlib.h>

// Définition d’un noeud
typedef struct Noeud {
    int donnee;
    struct Noeud *suivant;
} Noeud;

// Crée un noeud avec une donnée
Noeud *creerNoeud(int data) {
    Noeud *nouvN = (Noeud*) malloc(sizeof(Noeud));
    nouvN->donnee = data;
    nouvN->suivant = NULL;
    return nouvN;
}

// Ajoute un noeud au début d’une liste circulaire
Noeud *ajouterDebut(Noeud *tete, int nouvDonnee) {
    Noeud *nouvNoeud = (Noeud*) malloc(sizeof(Noeud));
    nouvNoeud->donnee = nouvDonnee;
    if (tete == NULL) {
        nouvNoeud->suivant = nouvNoeud;
        return nouvNoeud;
    }
    Noeud *courant = tete;
    while (courant->suivant != tete)
        courant = courant->suivant;

    nouvNoeud->suivant = tete;
    courant->suivant = nouvNoeud;
    return nouvNoeud; // La nouvelle tête est le nouveau noeud
}

// Ajoute un noeud à la fin d’une liste circulaire
Noeud *ajouterFin(Noeud *tete, int nouvDonnee) {
    Noeud *nouvNoeud = (Noeud*) malloc(sizeof(Noeud));
    nouvNoeud->donnee = nouvDonnee;
    if (tete == NULL) {
        nouvNoeud->suivant = nouvNoeud;
        return nouvNoeud;
    }
    Noeud *courant = tete;
    while (courant->suivant != tete) {
        courant = courant->suivant;
    }
    courant->suivant = nouvNoeud;
    nouvNoeud->suivant = tete;
    return tete; // La tête ne change pas
}

// Affiche la liste
void afficherListe(Noeud *tete) {
    if (tete == NULL) {
        printf("La liste est vide.\n");
    } else {
        Noeud *courant = tete;
        printf("Liste : ");
        do {
            printf("%d -> ", courant->donnee);
            courant = courant->suivant;
        } while (courant != tete);
        printf("(retour à la tête)\n");
    }
}

int main() {
    int i, valeur, n;
    Noeud *tete = NULL;

    printf("Combien de valeurs voulez-vous entrer ? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Entrez la valeur %d : ", i + 1);
        scanf("%d", &valeur);
        tete = ajouterDebut(tete, valeur); // MAJ de la tête
    }

    afficherListe(tete);

    printf("\nAjout de la valeur 30 à la fin...\n");
    tete = ajouterFin(tete, 30); // MAJ de la tête si liste était vide
    afficherListe(tete);

    return 0;
}
