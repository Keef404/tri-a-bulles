# Tri à bulles : comparaison C et Python

Mesure du temps d'exécution d'un tri à bulles optimisé, écrit en C et en Python, dans le cas moyen, le meilleur cas et le pire cas.

> **English summary.** Benchmarks an optimised bubble sort in C and Python for average, best and worst cases, and records timings to CSV. First-year team project.

## Contexte

SAÉ 1.02, BUT Informatique 1re année, IUT de Créteil-Vitry (UPEC), 2024-2025.

## Équipe et rôle

Projet réalisé en équipe (groupe 6), dans lequel j'ai tenu un rôle important.

## Stack

C, Python 3.

## Architecture

```
c/           tri_bulles.c, fonction.h, main.c
python/      tri_bulles.py, main.py
resultats/   mesures enregistrées par le groupe (CSV)
```

## Lancement

```bash
gcc -Wno-error=implicit-function-declaration c/main.c c/tri_bulles.c -o tri
./tri
python python/main.py
```

Le programme demande la taille de départ et le cas à tester, puis augmente la taille par pas de 1 000 (jusqu'à 200 000 en C et 110 000 en Python). L'exécution complète peut être très longue. Les temps dépendent de la machine.

## Remarque

`main.c` appelle `run_program` sans prototype, d'où l'option de compilation ci-dessus.

## Droits

Projet réalisé en équipe dans le cadre d'une formation, publié avec l'accord des coéquipiers. Aucune licence n'est accordée : les droits restent à ses auteurs. Pour toute réutilisation, contactez-les.

## Contact

Enock KUEVI : enock.kuevi@gmail.com
