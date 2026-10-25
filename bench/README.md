# Banc de mesure (semaine 2)

Vérifie les budgets d'AGENTS.md à chaque version. Un budget dépassé bloque la version.

| Mesure | Budget | Comment |
|---|---|---|
| RAM, fenêtre ouverte au repos | ≤ 90 Mo | Working set après 60 s sans bouger (GetProcessMemoryInfo) |
| CPU au repos | 0 % | Temps CPU du processus sur 60 s |
| Images dessinées au repos | 0 | Compteur de PresentFrame |
| Carrousel en mouvement | 60 images/s, ≤ 5 % d'un cœur | Défilement automatique de 50 jaquettes |
| RAM en veille pendant un jeu | ≤ 25 Mo | Après EmptyWorkingSet |
| Première image | < 1 s (SSD) | Temps entre WinMain et le premier PresentFrame |

À faire : `bench/hurbex_bench.cpp` (lance hurbex.exe avec `--bench`, lit les compteurs, écrit un CSV)
et la commande à ajouter dans AGENTS.md.
Outils : Tracy https://github.com/wolfpld/tracy · Windows Performance Analyzer · RenderDoc https://renderdoc.org
