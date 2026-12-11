# Projet : Coloration de graphes avec C et OpenMP

## 1. Présentation

Ce projet étudie et compare deux algorithmes de coloration de graphes :

- **Greedy** : algorithme heuristique de coloration.
- **Backtracking** : algorithme exact permettant de rechercher une coloration optimale.

Chaque algorithme est implémenté en deux versions :
- Séquentielle.
- Parallèle avec OpenMP.

L'objectif est d'analyser les temps d'exécution et l'effet du parallélisme selon la taille du graphe et le nombre de threads.

## 2. Structure du projet

```text
Coloriage_Graphes/
├── graphs/                 # Graphes de test
├── include/
│   └── graph.h             # Définitions communes
├── src/
│   ├── graph.c
│   ├── greedy_seq.c
│   ├── greedy_omp.c
│   ├── backtracking_seq.c
│   ├── backtracking_omp.c
│   ├── benchmark.c
│   ├── generate_graphs.c
│   ├── generate_plots.c
│   └── gantt.c
├── results/                # Résultats CSV et graphiques SVG
├── compile.ps1
├── benchmark.ps1
├── Makefile
└── README.md
```

## 3. Environnement technique

- Langage : C
- Parallélisation : OpenMP
- Compilation : GCC / MinGW
- Système : Windows
- Graphes représentés par des matrices d'adjacence.
- Capacité maximale définie : `MAXV = 600`.

## 4. Compilation

Depuis le répertoire du projet, exécuter :

```powershell
.\compile.ps1
```

Ce script compile les programmes nécessaires :
- Génération des graphes.
- Greedy séquentiel et OpenMP.
- Backtracking séquentiel et OpenMP.
- Génération des graphiques.
- Génération du diagramme de Gantt.

## 5. Génération des graphes

Les graphes de test sont stockés dans le dossier `graphs/`.

Pour les régénérer :

```powershell
.\generate_graphs.exe
```

Les tailles disponibles comprennent 5, 10, 20, 50, 100, 200, 300 et 500 sommets.

## 6. Exécution des algorithmes

Exemples d'exécution :

```powershell
.\greedy_seq.exe graphs\graph_5.txt
```

```powershell
$env:OMP_NUM_THREADS=4
.\greedy_omp.exe graphs\graph_500.txt
```

```powershell
.\backtracking_seq.exe graphs\graph_5.txt
```

```powershell
.\backtracking_omp.exe graphs\graph_5.txt 20
```

Le deuxième argument de Backtracking OpenMP correspond au nombre de répétitions, tandis que le nombre de threads est contrôlé par `OMP_NUM_THREADS`.

## 7. Benchmark et mesures

Le benchmark permet de comparer les performances des versions séquentielles et parallèles.

Les mesures portent notamment sur :
- Les différentes tailles de graphes.
- Les nombres de threads : 1, 2, 4 et 8.
- Les temps d'exécution.
- Le speedup.
- L'efficacité parallèle.

Greedy est testé sur les différentes tailles. Backtracking, dont la complexité est exponentielle, est limité aux petits graphes.

Pour lancer le benchmark :

```powershell
.\benchmark.ps1
```

Les résultats sont enregistrés dans le dossier `results/` au format CSV.

## 8. Graphiques de performance

Pour générer les quatre graphiques :

```powershell
.\generate_plots.exe
```

Les fichiers produits sont :

- `plot_time_threads.svg` : temps d'exécution selon le nombre de threads.
- `plot_time_size.svg` : temps d'exécution selon la taille du graphe.
- `plot_speedup.svg` : speedup mesuré et référence idéale.
- `plot_efficiency.svg` : efficacité parallèle et référence idéale.

## 9. Diagramme de Gantt

Le diagramme de Gantt permet de visualiser l'exécution parallèle des tâches de Backtracking OpenMP.

Le programme `backtracking_omp.c` enregistre les informations d'exécution :
- Identifiant du thread.
- Nom de la tâche.
- Instant de début.
- Instant de fin.

Les mesures temporelles utilisent `QueryPerformanceCounter` sous Windows.

Pour produire le diagramme :

```powershell
.\backtracking_omp.exe graphs\graph_5.txt 20
.\gantt.exe
```

Les résultats sont enregistrés dans :

- `gantt_tasks.csv` : trace des tâches exécutées.
- `gantt.svg` : représentation graphique du Gantt.

Les tâches étant parfois très courtes, certaines barres sont agrandies visuellement pour faciliter leur lecture. Les durées exactes restent disponibles dans les données de la trace.

## 10. Interprétation et limites

Greedy est rapide, mais ne garantit pas toujours une coloration optimale.

Backtracking recherche une solution exacte, mais son coût augmente fortement avec la taille du graphe. Il est donc réservé aux petites instances dans ce projet.

La parallélisation ne garantit pas systématiquement une accélération. Les coûts de création et de synchronisation des tâches peuvent dépasser les gains apportés par plusieurs threads.

Le speedup est calculé par :

\[
Speedup(p)=\frac{T_{séquentiel}}{T_{parallèle}(p)}
\]

L'efficacité parallèle est calculée par :

\[
Efficacité(p)=\frac{Speedup(p)}{p}
\]

Les résultats doivent être interprétés en tenant compte de la configuration matérielle utilisée.

## 11. Conclusion

Ce projet met en pratique les algorithmes de coloration de graphes et la programmation parallèle avec OpenMP.

La comparaison des versions séquentielles et parallèles permet d'étudier l'influence de la taille des graphes et du nombre de threads sur les performances.

Les fichiers CSV, les graphiques SVG et le diagramme de Gantt permettent de présenter et d'analyser les résultats expérimentaux.