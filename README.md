# SimProd: une application pour simuler la production hydro-électrique

« SimProd », ou « Simulation de la production » est une application programmée
en C permettant de simuler la production et le transport d'électricité.

## Dépendances

Pour compiler le programme, il faut d'abord installer les éléments suivants:

* [GCC](https://gcc.gnu.org/), la collection de compilateurs GNU, ou tout autre
  compilateurs pour le langage C;
* [CMake](https://cmake.org/), un outils facilitant la construction, le
  paquetage et la distribution de projets.
* [Jansson](https://github.com/akheron/jansson), une bibliothèque C pour
  manipuler des données au format JSON
* [Libtap](https://github.com/zorgnax/libtap), une bibliothèque C pour mettre
  en place des tests unitaires

## Construction

Après avoir installé un compilateur C et CMake, on peut installer les autres
dépendances à l'aide des sous-modules Git:

```sh
$ git submodule update --init
```

Ensuite, on peut construire le projet:

```sh
# Se placer d'abord à la racine du projet
# Puis créer un répertoire qui accueillera les fichiers compilés
# Note: 'build' est souvent utilisé pour nommer ce répertoire, mais on peut
# donner n'importe quel nom
$ mkdir build
$ cd build
# Lancer l'étape de configuration et de génération
$ cmake ..
# Lancer la compilation
$ make
```

L'exécutable principal se nomme `simprod` et se trouve à la racine du
répertoire `build`. Il peut être invoqué sans argument:

```sh
$ ./simprod
```

## Tests

Lors de la construction, il y a aussi des exécutables de test qui sont
produits. Ils peuvent être invoqués séparément ou tous ensembles, afin de
vérifier que le comportement des modules du programme est bien celui qui est
attendu:

```sh
# Pour lancer tous les tests
$ make test
# Pour lancer un exécutable de test spécifique (par exemple test_timeline)
$ ./test_timeline
```
