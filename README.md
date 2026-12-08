# Minuteur TUI

[Français](#français) · [English](#english)

![Décompte de trois secondes, puis passage au chronomètre et à l’anglais.](docs/minuteur-demo.gif)

## Français

Compte à rebours et chronomètre dans le terminal, en C++20 avec FTXUI. L’affichage à volets indique les heures, les minutes et les secondes jusqu’à `99:59:59`.

### Installation

CMake 3.24+, un compilateur C++20 et un terminal UTF-8. La première configuration télécharge FTXUI 7.0.3.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/minuteur
```

### Commandes

| Touche | Action |
| --- | --- |
| `Tab` | Changer de mode. Le mode quitté se met en pause. |
| `Espace` / `Entrée` | Démarrer, mettre en pause, reprendre ou relancer. |
| `←` / `→` | Sélectionner un champ du compte à rebours à l’arrêt ou en pause. |
| `↑` / `↓` ou chiffres | Régler le champ. Deux chiffres passent au champ suivant. |
| `R` | Rétablir la durée réglée ou remettre le chronomètre à zéro. |
| `L` | Choisir Auto, Français ou English. |
| `Q` / `Échap` | Quitter. |

Le compte à rebours est préréglé sur cinq minutes. Pour saisir `00:01:30`, sélectionnez les heures et tapez `000130`. Modifier un compte à rebours en pause fixe une nouvelle durée de départ.

Le mode Auto lit `LC_ALL`, `LC_MESSAGES` puis `LANG`. Les paramètres régionaux français affichent l’interface en français. L’anglais sert de langue par défaut. Le choix de langue est enregistré dans `$XDG_CONFIG_HOME/minuteur/language` ou `~/.config/minuteur/language`.

## English

A terminal countdown and stopwatch built with C++20 and FTXUI. The split-flap display shows hours, minutes and seconds up to `99:59:59`.

Build with CMake 3.24+ and a C++20 compiler, then run `./build/minuteur` in a UTF-8 terminal. The [build commands](#installation) download FTXUI 7.0.3 on first configuration.

| Key | Action |
| --- | --- |
| `Tab` | Switch modes and pause the mode you leave. |
| `Space` / `Enter` | Start, pause, resume or restart. |
| `←` / `→` | Select a countdown field while stopped or paused. |
| `↑` / `↓` or digits | Edit the field. Two digits move to the next field. |
| `R` | Restore the countdown preset or reset the stopwatch. |
| `L` | Cycle through Auto, Français and English. |
| `Q` / `Esc` | Quit. |

The countdown starts with a five-minute preset. To enter `00:01:30`, select hours and type `000130`. Editing a paused countdown sets a new preset.

Auto checks `LC_ALL`, `LC_MESSAGES` and `LANG` in that order. French locales use French, and English is the default. The language setting is saved to `$XDG_CONFIG_HOME/minuteur/language` or `~/.config/minuteur/language`.
