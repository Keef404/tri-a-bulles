import random
import time

def echanger(tab, i, j):
    tab[i], tab[j] = tab[j], tab[i]

def tri_a_bulle_optimise(tab):
    n = len(tab)
    for i in range(n - 1):
        echange = False
        for j in range(n - 1 - i):
            if tab[j] > tab[j + 1]:
                echanger(tab, j, j + 1)
                echange = True
        if not echange:
            break

def generer_tableau_aleatoire(n):
    return [random.randint(0, 100) for _ in range(n)]

def generer_tableau_trie(n):
    return [i + 1 for i in range(n)]

def generer_tableau_decroissant(n):
    return [n - i for i in range(n)]

def mesurer_temps_execution(tri_function, tab):
    start_time = time.perf_counter()
    tri_function(tab)
    end_time = time.perf_counter()
    return end_time - start_time

def enregistrer_resultats(fichier, cas, taille, temps):
    with open(fichier, "a") as f:
        f.write(f"{cas}; {taille}; {temps:.6f}\n")

def run_program():
    n = int(input("Entrez la taille initiale du tableau (doit être <= 110000): "))
    if n > 110000:
        print("Erreur : la taille initiale doit être inférieure ou égale à 110000.")
        return

    print("Choisissez le cas à tester :")
    print("1. Cas moyen (Tableau aléatoire)")
    print("2. Meilleur cas (Tableau trié en ordre croissant)")
    print("3. Pire cas (Tableau trié en ordre décroissant)")
    choix = int(input("Entrez votre choix (1/2/3): "))

    cas_map = {1: "Cas moyen", 2: "Meilleur cas", 3: "Pire cas"}
    tableau_generator = {
        1: generer_tableau_aleatoire,
        2: generer_tableau_trie,
        3: generer_tableau_decroissant,
    }

    if choix not in cas_map:
        print("Choix invalide !")
        return

    fichier_resultats = "resultats_Python.csv"
    with open(fichier_resultats, "a") as f:
        f.write("Cas; Taille; Tmp(s)\n")

    for taille in range(n, 110001, 1000):
        tab = tableau_generator[choix](taille)
        temps_execution = mesurer_temps_execution(tri_a_bulle_optimise, tab)
        print(f"Taille du tableau : {taille}; Temps d'exécution : {temps_execution:.6f} secondes")
        enregistrer_resultats(fichier_resultats, cas_map[choix], taille, temps_execution)

    print(f"Résultats enregistrés dans {fichier_resultats}.")
