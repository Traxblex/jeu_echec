Projet: Jeu d'echecs minimal (C)

Caractéristiques:
- Pièces: Tour, Reine, Fou, Cheval
- Plateau: 8x8
- Modes: 2 joueurs (local) ou joueur vs ordinateur (IA aléatoire)
- Sauvegarde et chargement de partie (fichier texte simple)

Fichiers créés:
- main.c, game.c, game.h, ai.c, save.c, Makefile

Compilation (Windows with MinGW / Linux):

```
make
```

Exécution:

```
./jeu_echec
```

Commandes dans le jeu:
- Entrer un coup au format `a1b3` (source+destination)
- `save nomfichier` : sauvegarder la partie
- `quit` : quitter

Remarques:
- Le jeu ne gère pas les rois ni les échecs/échec-et-mat; la partie se termine lorsqu'un camp n'a plus de pièces.
- L'IA est très basique (choisit un coup aléatoire parmi les légaux).

Souhaitez-vous que j'ajoute:
- gestion du roi et des règles complètes (échec/échec-et-mat)
- IA plus forte (minimax)
- interface graphique (SDL/ncurses)
