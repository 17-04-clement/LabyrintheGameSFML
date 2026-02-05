Pour compiler le main.cpp en mode développeur on fait : (dans build)

    g++.exe -std=c++17 ..\src\main.cpp -o labyrintheGame.exe -lsfml-graphics -lsfml-window -lsfml-system -DDEV 

    g++.exe -std=c++17 ..\src\main.cpp ..\resources\icone\iconelabyrinthe.o -o labyrintheGame.exe -lsfml-graphics -lsfml-window -lsfml-system -DDEV -lcomdlg32 -luuid -loleaut32 -lole32

    (-DDEV <- option en rapport avec les chemin du dossier resources (soit ../resources avec mon architecture en mode dev et /resources pour quand on distribue le .exe pour quelqu'un...))
    (+ ajout de l'option -mwindows si on veut pas que le .exe se lance avec un terminal... (mais en mode dev, vaut mieux l'avoir pour voir les cout, cerr, ...))


Puis en mode distribuer on fait ça :

    g++.exe -std=c++17 ..\src\main.cpp -o labyrintheGame.exe -lsfml-graphics -lsfml-window -lsfml-system -mwindows

    g++.exe -std=c++17 ..\src\main.cpp ..\resources\icone\iconelabyrinthe.o -o labyrintheGame.exe -lsfml-graphics -lsfml-window -lsfml-system -lcomdlg32 -luuid -loleaut32 -lole32 -mwindows


Pour ajouter une icones à l'exécutable :

    - D'abord on créer un .o en lien avec un .ico et un fichier .rc : (j'ai fait ça dans le dossier icone de resources)

        windres -i iconeLabyrinthe.rc -o iconelabyrinthe.o --use-temp-file


Puis pour lancer le jeu :

    ./labyrintheGame.exe


Labyrinthe SFML – Notes de code (Comprendre mon code) :


Points clés SFML 3

    event.is<Event::Closed>() pour fermer la fenêtre.

    sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) pour détecter clic gauche.

    Position souris récupérée via sf::Mouse::getPosition(window) et convertie en Vector2f pour collisions avec boutons.

    Pas d’accès direct event.mouseButton ou event.as<> (SFML 3 a changé l’API).



Voici une petite liste d’idées pour améliorer ou étendre le projet :

Améliorations graphiques

    Textures à la place des couleurs unies pour le sol, les murs et le joueur.

    Effets visuels quand tu gagnes ou perds (pétales, confettis, flash…).

    Transitions douces (fade-in/fade-out) entre le jeu et l’écran de victoire.


Gameplay

    Plusieurs niveaux avec des cartes différentes.

    Timer plus avancé : record du joueur, affichage du meilleur temps.

    Collectibles / bonus à ramasser dans le labyrinthe.

    Mauvaises cases / pièges qui font perdre du temps ou renvoient au départ.


UI et interactivité

    Menu principal avec un bouton “Options”.

    Affichage des touches à utilisé ou instructions à l’écran (dans options du genre : comment jouer ?)


Autre astuces pratique :

    Classes : Player, Game, Button.

    Système de sauvegarde.

    Nouveaux niveaux ou pièges.

    Son et musique (musique de fond, sons de déplacement, victoire…).


Fun / avancé

    IA ennemie qui te poursuit dans le labyrinthe.

    Labyrinthe généré aléatoirement à chaque partie.

    Modes multijoueur ou course contre le temps.



LABYRINTHE 32*32 - Ficher du level 1 :

################################
#...#.....#....#.....#.........#
#.#.#.###.#.##.#.###.#.#######.#
#.#.....#....#.....#.........#.#
#.#####.####.#####.#######.#.#.#
#.....#....#...#.........#.#...#
#####.####.###.#.#######.#.###.#
#...#....#...#...#.....#.....#.#
#.#.####.###.###.#.###.#####.#.#
#.#....#...#.....#...#.....#...#
#.####.###.#####.###.#####.###.#
#....#...#...###.........#...#.#
####.###.###.#.#########.###.#.#
#......#.....#.....#...#...#...#
#.####.#########.#.###.###.###.#
#.#........##....#...#.....#...#
#.#.######.###.#.###.#####.###.#
#........#...#.....#...#.....#.#
#.######.###.#####.###.#####.#.#
#......#...#.....#...#.....#...#
#.####.###.#####.###.#####.###.#
#........#.....#.........#...#.#
##.#####.#####.#########.###.#.#
#.....##.........##............#
#.#####..#####.####.##########.#
#..............................#
#.###.#.#########.#.#.########.#
#.....#...........#.#.......##.#
#.###.####.###.####.####.##.##.#
#.##.......###...........##....#
#....#####.....#########....##G#
################################