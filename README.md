# 42sh

## Description

**42sh** est un shell Unix respectant le comportement de `tcsh`, développé dans le cadre du cursus Epitech. Il permet d’interpréter des commandes, d’exécuter des programmes, de gérer les jobs, l’historique, les alias et bien d'autres fonctionnalités avancées d'un shell moderne.

## Fonctionnalités

- Exécution de commandes simples
- Gestion des redirections (`>`, `>>`, `<`)
- Pipes (`|`)
- Gestion des points-virgules (`;`)
- Variables locales et d'environnement
- Commandes intégrées (builtins) :
  - `cd`, `exit`, `set`, `unset`, `setenv`, `unsetenv`
- Globbing (`*`, `?`, etc.)
- Gestion des alias (`alias`, `unalias`)
- Historique de commandes (`history`)
- Complétion automatique (`Tab`)
- Job control (`&`, `fg`, `bg`, `jobs`)
- Mode interactif (lecture ligne par ligne)
- Mode non interactif (`echo "ls" | ./42sh`)
- Fichier de configuration `.42shrc` lu à l'exécution

## Compilation

```bash
make
```

### Nettoyage

```bash
make clean      # Supprime les fichiers objets
make fclean     # Supprime aussi les exécutables
make re         # Recompile entièrement
```

## Lancer le shell

```bash
./42sh
```

## Tests

```bash
make tests_run
```

Les tests unitaires utilisent la bibliothèque `criterion`. Des tests shell supplémentaires sont disponibles via :

```bash
make shell_tests_failures
make shell_tests_all
```

## Structure du projet

```
42sh/
├── include/           # Fichiers headers
├── lib/my/            # Librairie personnelle
├── src/               # Sources principales
├── tests/             # Tests unitaires
├── Makefile           # Compilation
└── 42sh               # Binaire compilé
```

## Contributeurs

- [danbmg](https://github.com/danbmg)
- [TimotheeO](https://github.com/TimotheeO)
- [TheoDsh](https://github.com/TheoDsh)
- [Matraphlu](https://github.com/Matraphlu)
- [JurassicX](https://github.com/JurassicX)
