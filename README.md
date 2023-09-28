# SimProd: une application pour simuler la production hydro-électrique

« SimProd », ou « Simulation de la production » est une application programmée
en C permettant de simuler la production et le transport d'électricité.

## Dépendances

Pour compiler le programme, il faut d'abord installer les éléments suivants:

* [GCC](https://gcc.gnu.org/), la collection de compilateurs GNU, ou tout autre
  compilateurs pour le langage C;
* [CMake](https://cmake.org/), un outils facilitant la construction, le
  paquetage et la distribution de projets.

## Construction

Pour compiler le programme:

```sh
# Se placer d'abord à la racine du projet
$ mkdir build
$ cd build
$ cmake ..
$ make
```

L'exécutable principal se nomme `simprod`.

## Tests

Lors de la construction, il y a aussi des exécutables de test:

```sh
# Pour lancer tous les tests
$ make test
# Pour lancer un exécutable de test spécifique (par exemple test_timeline)
$ ./test_timeline
```
