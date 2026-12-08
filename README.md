# Minuteur TUI

Compte à rebours et chronomètre en C++20 avec FTXUI. Le plein écran affiche trois cartes à volets pour les heures, les minutes et les secondes. Dans un petit terminal, les cartes passent à un format compact.

## Compiler et lancer

Il faut CMake 3.24 ou plus récent, un compilateur C++20 et un terminal UTF-8. CMake télécharge FTXUI 7.0.3 à la première configuration.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/minuteur
```

## Commandes

| Touche | Action |
| --- | --- |
| `Tab` | Basculer entre compte à rebours et chronomètre. Le mode quitté se met en pause. |
| `Espace` ou `Entrée` | Démarrer, mettre en pause, reprendre ou relancer. |
| `R` | Rétablir la durée réglée ou remettre le chronomètre à zéro. |
| `←` / `→` | Choisir un champ du compte à rebours à l’arrêt ou en pause. |
| `↑` / `↓` ou chiffres | Régler le champ choisi. Après deux chiffres, le champ suivant est sélectionné. |
| `Q` ou `Échap` | Quitter. |

Le compte à rebours est préréglé sur cinq minutes et s’arrête à zéro. Modifier le temps affiché en pause en fait la nouvelle durée de référence. Pour saisir `00:01:30`, sélectionnez les heures et tapez `000130`. L’affichage va jusqu’à `99:59:59` dans les deux modes.
