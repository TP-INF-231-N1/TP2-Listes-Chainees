#include <stdio.h>
#include <stdlib.h>

// Définition d’un noeud de la liste doublement chaînée
typedef struct Noeud {
    int donnee;
    struct Noeud *suivant;
    struct Noeud *precedent;
} Noeud;

// Crée un noeud
Noeud *creerNoeud(int data) {
    Noeud *nouvN = (Noeud*) malloc(sizeof(Noeud));
    nouvN->donnee = data;
    nouvN->suivant = nouvN->precedent = NULL;
    return nouvN;
}

// Ajouter un noeud au début d'une liste doublement chaînée circulaire
Noeud *ajouterDebut(Noeud *tete, int valeur) {
    Noeud *nouvNoeud = creerNoeud(valeur);
    
    if (tete == NULL) {
        nouvNoeud->suivant = nouvNoeud;
        nouvNoeud->precedent = nouvNoeud;
        return nouvNoeud;
    }

    Noeud *dernier = tete->precedent;

    nouvNoeud->suivant = tete;
    nouvNoeud->precedent = dernier;
    tete->precedent = nouvNoeud;
    dernier->suivant = nouvNoeud;

    return nouvNoeud; // La nouvelle tête
}

// Ajouter un noeud à la fin d'une liste doublement chaînée circulaire
Noeud *ajouterFin(Noeud *tete, int valeur) {
    Noeud *nouvNoeud = creerNoeud(valeur);

    if (tete == NULL) {
        nouvNoeud->suivant = nouvNoeud;
        nouvNoeud->precedent = nouvNoeud;
        return nouvNoeud;
    }

    Noeud *dernier = tete->precedent;

    dernier->suivant = nouvNoeud;
    nouvNoeud->precedent = dernier;
    nouvNoeud->suivant = tete;
    tete->precedent = nouvNoeud;

    return tete; // La tête reste la même
}

// Affiche la liste dans le sens direct
void afficherListe(Noeud *tete) {
    if (tete == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    Noeud *courant = tete;
    printf("Liste (sens direct): ");
    do {
        printf("%d -> ", courant->donnee);
        courant = courant->suivant;
    } while (courant != tete);
    printf("(retour à la tête)\n");
}

// Affiche la liste dans le sens inverse
void afficherListeInverse(Noeud *tete) {
    if (tete == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    Noeud *courant = tete->precedent;
    printf("Liste (sens inverse): ");
    do {
        printf("%d -> ", courant->donnee);
        courant = courant->precedent;
    } while (courant != tete->precedent);
    printf("(retour au dernier)\n");
}

int main() {
    int n, valeur, choix;
    Noeud *tete = NULL;

    printf("Combien de valeurs voulez-vous entrer ? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Entrez la valeur %d : ", i + 1);
        scanf("%d", &valeur);

        printf("Où voulez-vous l'insérer ? (1 = début, 2 = fin) : ");
        scanf("%d", &choix);

        if (choix == 1) {
            tete = ajouterDebut(tete, valeur);
        } else if (choix == 2) {
            tete = ajouterFin(tete, valeur);
        } else {
            printf("Choix invalide. Valeur ignorée.\n");
        }
    }

    afficherListe(tete);
    afficherListeInverse(tete);

    return 0;
}
