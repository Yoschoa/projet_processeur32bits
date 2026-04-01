# 💻 Conception d'un Microcontrôleur 32 bits (Assembleur & ISS)

Bienvenue sur le dépôt de mon projet final d'architecture des ordinateurs et de programmation en C.

Conformément aux consignes qui exigeaient un développement entièrement de zéro , ce projet implémente une chaîne d'exécution complète pour un processeur 32 bits personnalisé. Il est composé de deux parties majeures :

1. **Un Assembleur (Assembler) :** Capable de lire du code source `.asm`, de l'analyser, et de l'encoder en langage machine (hexadécimal).

2. **Un Simulateur de Jeu d'Instructions (ISS) :** Une machine virtuelle capable de charger la mémoire, et d'exécuter les instructions via un cycle classique _Fetch-Decode-Execute_.

## 🏗️ 1. Architecture Globale et Interface (CLI)

Afin de rendre ce programme professionnel et robuste, j'ai implémenté une interface en ligne de commande utilisant la bibliothèque standard `<unistd.h>` et la fonction `getopt`.

## 🛠️ Prérequis et Configuration de l'Environnement

Ce projet a été développé en C standard, mais il s'appuie sur des bibliothèques POSIX (`<regex.h>` pour l'analyse syntaxique et `<unistd.h>` pour la gestion des arguments CLI). Par conséquent, l'environnement d'exécution doit être préparé en fonction de votre système d'exploitation.

### 1. Outils nécessaires

Pour compiler et exécuter ce projet, votre machine doit disposer de :

* **GCC (GNU Compiler Collection)** : Le compilateur C.

* **Make** : L'utilitaire pour automatiser la compilation via le fichier `Makefile`.

### 2. Installation selon votre Système d'Exploitation

**🐧 Sous Linux (Debian / Ubuntu / etc.)**

L'environnement est nativement compatible. Il suffit d'installer les paquets de compilation de base si ce n'est pas déjà fait :
```
sudo apt update
sudo apt install build-essential
```
**🍎 Sous macOS**

Les bibliothèques POSIX sont incluses nativement. Installez simplement les outils de développement d'Apple via le terminal :
```
xcode-select --install
```
**🪟 Sous Windows**

Puisque Windows ne supporte pas nativement les bibliothèques POSIX comme `<regex.h>`, il est **fortement recommandé** d'utiliser **WSL (Windows Subsystem for Linux)**.

1. Ouvrez PowerShell en tant qu'administrateur et installez WSL :
   ```
   wsl --install
   ```
2. Redémarrez votre PC, ouvrez le terminal Ubuntu (qui vient d'être installé), et exécutez la commande Linux ci-dessus (`sudo apt install build-essential`).

3. Compilez et exécutez le projet directement depuis ce terminal Linux ! _(Alternative : Vous pouvez également utiliser MSYS2 ou Cygwin/MinGW)._

### 3. Téléchargement et Préparation

Une fois l'environnement prêt, ouvrez votre terminal, naviguez jusqu'au dossier racine du projet (là où se trouve le `Makefile`) et vous êtes prêt à compiler !

### 🛠️ Options d'exécution

Le programme central `./processor` accepte les flags suivants :

* `-a <fichier.asm>` : Fournit le code source assembleur à compiler.

* `-d <fichier.bin>` : Spécifie le fichier de destination pour les instructions assemblées (obligatoire si `-a` est utilisé).

* `-i <fichier.bin>` : Permet de fournir un fichier d'instructions pré-assemblé (pour exécuter l'ISS seul).

* `-r <fichier.bin>` : _(Optionnel)_ Fournit un fichier pour initialiser la mémoire de données.

**Exemple d'exécution complète (Compilation + Simulation) :**
```
./processor -a test1.asm -d output.hex -r data.hex
```
**Exemple d'exécution de l'ISS seul sans mémoire de données :**
```
./processor -i instructions.hex
```
_Note de conception :_ Si le flag `-r` n'est pas fourni, le programme initialise automatiquement la mémoire de données à zéro avec une taille d'affichage par défaut pour faciliter le débogage.

## ⚙️ 2. L'Assembleur : Conception et Choix Techniques

L'assembleur est défini dans `assembler.c` et gère un jeu de 19 instructions (`ADD`, `SUB`, `LOAD`, `STORE`, `SCALL`, etc.).

### Architecture en Deux Passes (Two-Pass Assembler)

Pour gérer les "sauts vers l'avant" (forward jumps), on a optées pour une architecture en deux passes :

1. **Première passe :** Le fichier est parcouru pour repérer les labels (ex: `BOUCLE:`). Leurs adresses (basées sur le `locationCounter`) sont stockées dans une table de symboles `labelTable`.

2. **Deuxième passe :** Le fichier est relu et les instructions sont encodées. Lorsqu'un label est rencontré en opérande (ex: `JMP BOUCLE`), l'assembleur retrouve son adresse dans la table et l'intègre au mot binaire.

### Parsing avancé avec les Expressions Régulières (Regex POSIX)

Pour analyser le texte de manière infaillible, j'ai utilisé la bibliothèque `<regex.h>`.

Au lieu d'utiliser des `strtok` complexes pour gérer les espaces imprévisibles, j'ai conçu 5 motifs Regex distincts :

* `patternEmpty` et `patternComment` : Pour ignorer les lignes vides ou les commentaires (`//`, `#`, `;;`).

* `patternLabel` et `patternLabelInstr` : Pour capturer de manière sécurisée les labels, même s'ils sont séparés des "deux-points" par des espaces ou tabulations.

### Le Masquage Binaire et le Complément à Deux

La fonction `encode()` construit le mot de 32 bits final en utilisant des opérations de décalage (`<<`) et de masquage binaire (`|`).

* **Choix de conception crucial :** Pour encoder des valeurs immédiates négatives, j'ai appliqué un masque `& 0xFFFF` ou `& 0x3FFFFF` selon le format de l'instruction. Cela permet de tronquer proprement les entiers signés générés par le C en Complément à 2, évitant ainsi la corruption de l'Opcode lors du décalage. J'ai également intégré un système de vérification des limites (Bounds Checking) pour prévenir l'utilisateur si une valeur immédiate dépasse la capacité d'un champ de 16 bits (-32768 à 32767).

### Format de sortie lisible (ASCII Hex)

Plutôt que d'écrire des octets binaires invisibles, l'assembleur génère un fichier texte au format "Adresse - Donnée" (ex: `0x00000000 0x08200001`). Cela rend le processus transparent et vérifiable à l'œil nu par un développeur.

## 3. Le Simulateur (ISS) : Comportement Matériel

L'ISS est le cœur du processeur, défini dans `iss.c`. Il possède `NUM_REGISTERS = 32` registres et `MEMORY_SIZE = 1024` mots de mémoire.

### Le registre `R0` (Hardwired to Zero)

Pour respecter les conventions des architectures RISC réelles, le registre `R0` est physiquement immuable et vaut toujours `0`. J'ai implémenté cela en ajoutant la ligne `registers[0] = 0;` à la toute fin de la fonction `execute()`, ce qui écrase systématiquement toute tentative de modification de `R0` par une instruction (comme un saut sauvegardant son adresse de retour).

### Les Appels Système (SCALL)

L'instruction `scall` gère les Entrées/Sorties, notamment :

* `SCALL 0` : Lecture d'un entier clavier via `scanf` dans le registre `R1`.

* `SCALL 1` : Impression de l'entier contenu dans `R1`.

* `SCALL 4 (Print String)` :  l'ISS traite la valeur de `R1` comme une adresse de sa propre mémoire virtuelle. Il boucle sur `dataMemory` et imprime les caractères un par un jusqu'à rencontrer un caractère nul (`\0`).

## ⏱️ 4. Métriques de Performances et Sécurité Mémoire

À la fin de la simulation dans `main.c`, le processeur affiche des statistiques de performances.

* J'utilise la bibliotheque  `<time.h>` et la fonction `clock()` pour encadrer la boucle `while(running)` de l'ISS.

* Cela permet de calculer le temps d'exécution réel du processeur virtuel et d'en déduire sa **Fréquence d'Horloge (Hz)** en divisant le nombre d'instructions par le temps pris.

Enfin, une grande attention a été portée à la **gestion de la mémoire hôte**. Le programme garantit que tous les descripteurs de fichiers (`FILE*`) alloués par l'assembleur ou l'ISS sont correctement fermés avec `fclose()` avant le `return 0;`, évitant toute fuite de mémoire système (Memory Leaks).

## 🎓 Bilan Personnel

Développer cette architecture _from scratch_ a été un défi technique passionnant. Cela m'a permis de démystifier le lien fondamental entre le code logiciel (C), la manipulation des bits, et la logique matérielle d'un processeur (ALU, gestion du Program Counter `pc`, accès mémoire). 
