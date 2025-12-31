---
jupytext:
  text_representation:
    extension: .md
    format_name: myst
    format_version: 0.13
kernelspec:
  display_name: Python 3 (ipykernel)
  language: python
  name: python3
---

# Rapport de projet Image

+++

## Auteurs

- XXX, xxx, xxx@universite-paris-saclay.fr, LDD1 IM
- XXX, xxx, xxx@universite-paris-saclay.fr, LDD1 IM

+++

## Résumé du travail effectué

- Partie 1: Entièrement traitée, documentée et testée
- Partie 2: Entièrement traitée, documentée et testée
- Partie 3: Entièrement traitée, documentée et testée
- Partie 4: Entièrement traitée, documentée et testée
- Partie 5: Entièrement traitée, documentée et testée
- Partie 6: Entièrement traitée, documentée et testée

+++

## Partie 1

+++

### Compilation et exécution de pbm-tout-en-un

```{code-cell} ipython3
%%bash --login
clang++ pbm-tout-en-un.cpp -o pbm-tout-en-un
./pbm-tout-en-un
```

### Vérification des images obtenues (avec commentaire)

```{code-cell} ipython3
# Vérification d'une des images obtenues
from open_ppm import open_ppm               # importe la commande open_ppm fournie
im = open_ppm("pbm/code.pbm")               # charge l'image
im.resize((160, 160))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
from open_ppm import open_ppm               # importe la commande open_ppm fournie
im = open_ppm("pbm/smiley.pbm")               # charge l'image
im.resize((80, 80))                         # affiche l'image avec une taille donnée
```

## Partie 2

+++

### Compilation et excution de pgm-tout-en-un

```{code-cell} ipython3
%%bash --login
clang++ pgm-tout-en-un.cpp -o pgm-tout-en-un
./pgm-tout-en-un
```

### Vérification des images obtenues

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("pgm/brain.pgm")               # charge l'image
im.resize((255, 200))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("pgm/brain-inverse.pgm")       # charge l'image
im.resize((255, 200))                         # affiche l'image avec une taille donnée
```

## Partie 3

+++

### Compilation et exécution de sobel-tout-en-un.cpp format non jpg

```{code-cell} ipython3
%%bash --login
clang++ sobel-tout-en-un.cpp -o sobel-tout-en-un
./sobel-tout-en-un
```

### Image House filtre sobel

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("sobel/House.256.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

### Exécution de sobel-tout-en-un format jpg

```{code-cell} ipython3
%%bash --login
./sobel-tout-en-un -jpg
```

```{code-cell} ipython3
%%bash --login
magick -compress None sobel/Willis.512.pgm sobel/Willis.512.jpg
```

![Image Willis JPG](sobel/Willis.512.jpg)

+++

### Compilation et exécution de seuillage-tout-en-un.cpp

```{code-cell} ipython3
%%bash --login
clang++ seuillage-tout-en-un.cpp -o seuillage-tout-en-un
./seuillage-tout-en-un
```

### Image Willis seuillage simple

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage/Willis.512.pgm")       # charge l'image
im.resize((255, 255)) 
```

### Image Willis double seuillage

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage_double/Willis.512.pgm")       # charge l'image
im.resize((255, 255)) 
```

### Image Willis itératif double seuillage

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage_double/iteratif_Willis.512.pgm")       # charge l'image
im.resize((255, 255)) 
```

## Partie 4

+++

### Compilation de pgm-test et des fichiers dépendants puis exécution de pgm-test

```{code-cell} ipython3
%%bash --login
make all
```

### Vérification des tests

```{code-cell} ipython3
%%bash --login
./pgm-test
./sobel-test
./seuillage-test
```

### Vérification des images obtenues

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("pgm/illusion.pgm")       # charge l'image
im.resize((255, 200))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("pgm/illusion-inverse.pgm")       # charge l'image
im.resize((255, 200))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("sobel/Baboon.512.pgm")       # charge l'image
im.resize((255, 200))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage/House.256.pgm")       # charge l'image
im.resize((255, 200))                         # affiche l'image avec une taille donnée
```

### Test filtre sobel

```{code-cell} ipython3
%%bash --login
./TIN -e images/Willis.512.pgm sobel/Willis_partie4.512.pgm
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("sobel/Willis_partie4.512.pgm")       # charge l'image
im.resize((255, 255))                         # affiche l'image avec une taille donnée
```

### Test filtre seuillage simple

```{code-cell} ipython3
%%bash --login
./TIN -s images/Willis.512.pgm seuillage/Willis_partie4.512.pgm
```

### Test filtre double seuillage itératif

```{code-cell} ipython3
%%bash --login
./TIN -d images/Willis.512.pgm seuillage_double/Willis_partie4.512.pgm
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage_double/Willis_partie4.512.pgm")       # charge l'image
im.resize((255, 255))                         # affiche l'image avec une taille donnée
```

## Partie 5

+++

### Vérification des tests

```{code-cell} ipython3
%%bash --login
./ppm-test
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("ppm/House.256.ppm")       # charge l'image
im.resize((255, 255))                         # affiche l'image avec une taille donnée
```

### Exécution image House en couleur de gris

```{code-cell} ipython3
%%bash --login
./TIN -g "images/House.256.ppm" "gris-couleurs/House_partie5.256.ppm"
```

### Vérification des tests

```{code-cell} ipython3
%%bash --login
./gris-couleurs-test
```

### Affichage image House en couleur de gris

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("gris-couleurs/House_partie5.256.ppm")       # charge l'image
im.resize((255, 255))                         # affiche l'image avec une taille donnée
```

## Partie 6

+++

### Compilation

```{code-cell} ipython3
%%bash --login
make all
```

### Vérifications des tests

```{code-cell} ipython3
%%bash --login
./superpixel-test
```

### Affichage image Willis et Baboon avec superpixel

```{code-cell} ipython3
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("superpixel/Baboon.512.ppm")       # charge l'image
im.resize((255, 255))  
```

```{code-cell} ipython3
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("superpixel/Willis.512.ppm")       # charge l'image
im.resize((255, 255))  
```

### Affichage image Willis et Baboon avec superpixel et contours de chaque superpixel en bleu

```{code-cell} ipython3
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("superpixel/Baboon_contours.512.ppm")       # charge l'image
im.resize((255, 255))  
```

```{code-cell} ipython3
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("superpixel/Willis_contours.512.ppm")       # charge l'image
im.resize((255, 255))  
```

## Organisation du travail

Nous avons réparti le projet en deux parties.
XXX s’est occupé principalement des trois premières parties, portant sur la lecture, l’écriture et l’inversion des images aux formats PBM et PGM (parties 1 et 2). Il a ensuite traité la partie 3, consacrée à la détection de contours grâce au filtre de Sobel ainsi qu’aux algorithmes de seuillage, de double seuillage et de double seuillage itératif.

XXX a pris en charge les trois dernières parties, à commencer par la transformation du projet en une véritable bibliothèque de traitement d’images avec une compilation modulaire (partie 4). Il a ensuite travaillé sur la partie 5, portant sur le traitement des images au format PPM (en couleurs). Pour finir, il a conclu notre projet avec la segmentation en régions par la méthode des superpixels, basée sur l’algorithme des k-moyennes.

Le fait que le projet ait été réparti ne signifie pas que chacun ne connaît que sa propre partie : nous comprenons certains aspects la partie de l’autre, même si un peu moins bien que celui qui l’a directement implémentée.

+++

## Prise de recul

Prise de recul
Nous avons rencontré quelques difficultés durant ce projet :

XXX : Dans la partie sur le filtre de Sobel, une image refusait de s’ouvrir au format PGM. Nous avons donc dû la convertir en JPG avant de pouvoir l’afficher correctement.

Nous avons également eu du mal à trouver un algorithme plus concis et plus clair que le premier ( Pour le double seuillage ), qui vérifiait tous les cas possibles de manière un peu trop longue.

XXX : La partie sur les k-moyennes était assez complexe à implémenter et à optimiser
