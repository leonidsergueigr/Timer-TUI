# Minuteur TUI

[Français](#français) · [English](#english)

![Démonstration du décompte, du chronomètre et des changements de thème et de langue dans Minuteur TUI v1.0.0.](docs/minuteur-demo.gif)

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
| `T` | Changer de thème. |
| `Q` / `Échap` | Quitter. |

Le compte à rebours est préréglé sur cinq minutes. Pour saisir `00:01:30`, sélectionnez les heures et tapez `000130`. Modifier un compte à rebours en pause fixe une nouvelle durée de départ.

Le mode Auto lit `LC_ALL`, `LC_MESSAGES` puis `LANG`. Les paramètres régionaux français affichent l’interface en français. L’anglais sert de langue par défaut. Le choix de langue est enregistré dans `$XDG_CONFIG_HOME/minuteur/language` ou `~/.config/minuteur/language`.

### Thèmes

Les huit [thèmes intégrés](docs/themes.png) sont `classic`, `nord`, `gruvbox`, `dracula`, `matrix`, `paper`, `synthwave` et `minimal`. Appuyez sur `T` pour changer de thème. Le choix est conservé au prochain lancement.

```sh
theme_dir="${XDG_CONFIG_HOME:-$HOME/.config}/minuteur/themes"
mkdir -p "$theme_dir"
cp themes/exemple.theme "$theme_dir/mon-theme.theme"
```

Modifiez le fichier puis appuyez sur `T` pour parcourir les thèmes. Les fichiers sont relus à chaque changement. Le nom du fichier donne son nom au thème. Chaque thème part des réglages de `classic`. Les lignes invalides sont ignorées.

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
| `T` | Cycle through themes. |
| `Q` / `Esc` | Quit. |

The countdown starts with a five-minute preset. To enter `00:01:30`, select hours and type `000130`. Editing a paused countdown sets a new preset.

Auto checks `LC_ALL`, `LC_MESSAGES` and `LANG` in that order. French locales use French, and English is the default. The language setting is saved to `$XDG_CONFIG_HOME/minuteur/language` or `~/.config/minuteur/language`.

### Themes

The eight [built-in themes](docs/themes.png) are `classic`, `nord`, `gruvbox`, `dracula`, `matrix`, `paper`, `synthwave` and `minimal`. Press `T` to cycle through them. Your choice is saved for the next launch.

Copy `themes/exemple.theme` to `$XDG_CONFIG_HOME/minuteur/themes/` or `~/.config/minuteur/themes/` and name it `<name>.theme`. The app reloads theme files when you press `T`. Each theme starts with the `classic` settings and skips invalid lines.
