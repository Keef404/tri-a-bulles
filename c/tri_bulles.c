#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "fonction.h"

void echanger(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void tri_a_bulle_optimise(int tab[], int n) {
    bool echange;
    for (int i = 0; i < n - 1; i++) {
        echange = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (tab[j] > tab[j + 1]) {
                echanger(&tab[j], &tab[j + 1]);
                echange = true;
            }
        }
        if (!echange) {
            break;
        }
    }
}

void generer_tableau_aleatoire(int tab[], int n) {
    for (int i = 0; i < n; i++) {
        tab[i] = rand() % 100;
    }
}

void generer_tableau_trie(int tab[], int n) {
    for (int i = 0; i < n; i++) {
        tab[i] = i + 1;
    }
}

void generer_tableau_decroissant(int tab[], int n) {
    for (int i = 0; i < n; i++) {
        tab[i] = n - i;
    }
}
void run_program() {
    int n, choix;

    printf("Entrez la taille initiale du tableau (doit etre <= 200000): ");
    scanf("%d", &n);

    if (n > 200000) {
        printf("Erreur : la taille initiale doit être inférieure ou égale à 200000.\n");
        return;
    }

    printf("Choisissez le cas à tester :\n");
    printf("1. Cas moyen (Tableau aléatoire)\n");
    printf("2. Meilleur cas (Tableau trié en ordre croissant)\n");
    printf("3. Pire cas (Tableau trié en ordre décroissant)\n");
    printf("Entrez votre choix (1/2/3): ");
    scanf("%d", &choix);

    FILE *fp = fopen("resultats_C.csv", "a");
    if (fp == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier resultats_C.csv.\n");
        return;
    }

    if (ftell(fp) == 0) {
        fprintf(fp, "Cas; Taille; Tmp(s)\n");
    }

    srand(time(0));

    for (int taille = n; taille <= 200000; taille += 1000) {
        int *tab = (int *)malloc(taille * sizeof(int));
        if (tab == NULL) {
            printf("Erreur : allocation mémoire échouée pour la taille %d.\n", taille);
            fclose(fp);
            return;
        }

        switch (choix) {
            case 1:
                generer_tableau_aleatoire(tab, taille);
                break;
            case 2:
                generer_tableau_trie(tab, taille);
                break;
            case 3:
                generer_tableau_decroissant(tab, taille);
                break;
            default:
                printf("Choix invalide !\n");
                free(tab);
                fclose(fp);
                return;
        }

        clock_t start_time = clock();
        tri_a_bulle_optimise(tab, taille);
        clock_t end_time = clock();
        double cpu_time_used = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

        printf("Taille du tableau : %d; Temps d'exécution : %.6f secondes\n", taille, cpu_time_used);

        fprintf(fp, "%s; %d; %.6f\n",
                (choix == 1 ? "Cas moyen" : (choix == 2 ? "Meilleur cas" : "Pire cas")),
                taille, cpu_time_used);

        free(tab);
    }

    fclose(fp);
    printf("Résultats enregistrés dans resultats_C.csv.\n");
}
