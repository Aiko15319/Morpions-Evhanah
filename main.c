#include <stdio.h>
#include <stdlib.h>   /* rand, srand */
#include <time.h>     /* time */

/* Remplit les 9 cases avec un espace (case vide) */
void initialiserGrille(char board[3][3])
{
    for (int i = 0; i < 3; i++)          /* lignes */
        for (int j = 0; j < 3; j++)      /* colonnes */
            board[i][j] = ' ';
}

/* Affiche la grille avec les coordonnees de 1 a 3 */
void afficherGrille(char board[3][3])
{
    printf("\n    1   2   3\n");
    for (int i = 0; i < 3; i++) {
        printf("%d  ", i + 1);
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2)
                printf("|");
        }
        printf("\n");
        if (i < 2)
            printf("   ---+---+---\n");
    }
    printf("\n");
}

/* Lit le choix du menu : renvoie 1, 2 ou 3, ou 0 si la saisie est invalide */
int lireChoix(void)
{
    char ligne[100];
    int choix;
    char reste;

    if (fgets(ligne, sizeof ligne, stdin) == NULL)
        return 3;   /* plus de saisie : on quitte */

    /* exactement un entier, sans rien derriere (refuse 2abc et 2.5) */
    if (sscanf(ligne, "%d %c", &choix, &reste) != 1 || choix < 1 || choix > 3)
        return 0;

    return choix;
}

/* Demande un nom en un seul mot (19 caracteres maximum) */
void lireNom(char nom[20], int numero)
{
    char ligne[100];

    do {
        printf("Nom du joueur %d : ", numero);
        if (fgets(ligne, sizeof ligne, stdin) == NULL)
            exit(0);
    } while (sscanf(ligne, "%19s", nom) != 1);   /* recommence si vide */
}

/* Demande un coup au joueur jusqu'a ce qu'il soit valide, puis le joue */
void jouerHumain(char board[3][3], char symbole)
{
    char ligne[100];
    char reste;
    int x, y;

    while (1) {
        printf("Entrez X (colonne) et Y (ligne), exemple 2 3 : ");
        if (fgets(ligne, sizeof ligne, stdin) == NULL)
            exit(0);

        if (sscanf(ligne, "%d %d %c", &x, &y, &reste) != 2)
            printf("Saisie invalide : il faut deux entiers.\n");
        else if (x < 1 || x > 3 || y < 1 || y > 3)
            printf("Les coordonnees doivent etre entre 1 et 3.\n");
        else if (board[y - 1][x - 1] != ' ')
            printf("Cette case est deja occupee.\n");
        else {
            board[y - 1][x - 1] = symbole;
            return;   /* coup valide : on sort */
        }
    }
}

/* Ordinateur V1 : choisit une case libre au hasard */
void jouerOrdinateur(char board[3][3], char symbole)
{
    int i, j;

    do {
        i = rand() % 3;
        j = rand() % 3;
    } while (board[i][j] != ' ');

    board[i][j] = symbole;
}

/* Renvoie 1 si le symbole a 3 cases alignees, sinon 0 */
int aGagne(char board[3][3], char symbole)
{
    for (int i = 0; i < 3; i++) {
        /* ligne i */
        if (board[i][0] == symbole && board[i][1] == symbole && board[i][2] == symbole)
            return 1;
        /* colonne i */
        if (board[0][i] == symbole && board[1][i] == symbole && board[2][i] == symbole)
            return 1;
    }

    /* les 2 diagonales */
    if (board[0][0] == symbole && board[1][1] == symbole && board[2][2] == symbole)
        return 1;
    if (board[0][2] == symbole && board[1][1] == symbole && board[2][0] == symbole)
        return 1;

    return 0;
}

/* Cherche une case libre qui fait gagner "symbole" et y joue "pion".
   Renvoie 1 si une telle case existe, sinon 0. */
int essayerAlignement(char board[3][3], char symbole, char pion)
{
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = symbole;      /* on essaie */
                if (aGagne(board, symbole)) {
                    board[i][j] = pion;     /* on joue ici */
                    return 1;
                }
                board[i][j] = ' ';          /* on annule */
            }
        }
    }
    return 0;
}

/* Ordinateur V2 : gagner, bloquer, centre, coin, puis hasard (bords) */
void jouerStrategique(char board[3][3])
{
    int coins[4][2] = { {0, 0}, {0, 2}, {2, 0}, {2, 2} };

    if (essayerAlignement(board, 'O', 'O'))   /* 1. gagner */
        return;
    if (essayerAlignement(board, 'X', 'O'))   /* 2. bloquer */
        return;
    if (board[1][1] == ' ') {                 /* 3. centre */
        board[1][1] = 'O';
        return;
    }
    for (int k = 0; k < 4; k++) {             /* 4. un coin */
        int i = coins[k][0], j = coins[k][1];
        if (board[i][j] == ' ') {
            board[i][j] = 'O';
            return;
        }
    }
    jouerOrdinateur(board, 'O');              /* 5. il reste les bords */
}

/* Demande la difficulte : 1 = facile, 2 = difficile */
int lireNiveau(void)
{
    char ligne[100];
    char reste;
    int niveau;

    while (1) {
        printf("Niveau (1 = facile, 2 = difficile) : ");
        if (fgets(ligne, sizeof ligne, stdin) == NULL)
            exit(0);
        if (sscanf(ligne, "%d %c", &niveau, &reste) == 1 && (niveau == 1 || niveau == 2))
            return niveau;
        printf("Choix invalide, reessayez.\n");
    }
}

/* Deroule une partie : mode 1 = deux joueurs, mode 2 = contre l'ordinateur */
void jouerPartie(int mode)
{
    char board[3][3];
    char nom1[20];
    char nom2[20] = "Ordinateur";
    char symbole;
    int joueur, tour;
    int niveau = 1;

    lireNom(nom1, 1);
    if (mode == 1)
        lireNom(nom2, 2);
    else
        niveau = lireNiveau();

    initialiserGrille(board);
    joueur = rand() % 2;   /* 0 = joueur 1, 1 = joueur 2 */
    printf("\n%s joue X, %s joue O\n", nom1, nom2);
    afficherGrille(board);

    for (tour = 0; tour < 9; tour++) {
        symbole = (joueur == 0) ? 'X' : 'O';
        printf("Au tour de %s (%c)\n", joueur == 0 ? nom1 : nom2, symbole);

        if (mode == 2 && joueur == 1) {
            if (niveau == 1)
                jouerOrdinateur(board, symbole);
            else
                jouerStrategique(board);
        } else {
            jouerHumain(board, symbole);
        }

        afficherGrille(board);

        if (aGagne(board, symbole)) {
            printf("Victoire de %s !\n\n", joueur == 0 ? nom1 : nom2);
            return;   /* fin de la partie, retour au menu */
        }

        joueur = 1 - joueur;   /* on change de joueur */
    }

    printf("Match nul !\n\n");
}

int main(void)
{
    int choix;

    srand(time(NULL));   /* une seule fois au debut du programme */

    do {
        printf("=============================\n");
        printf("           MORPION\n");
        printf("=============================\n");
        printf("1. Joueur contre joueur\n");
        printf("2. Joueur contre ordinateur\n");
        printf("3. Quitter\n\n");
        printf("Votre choix : ");

        choix = lireChoix();

        switch (choix) {
        case 1:
            jouerPartie(1);
            break;
        case 2:
            jouerPartie(2);
            break;
        case 3:
            printf("Au revoir !\n");
            break;
        default:
            printf("Choix invalide, reessayez.\n\n");
        }
    } while (choix != 3);

    return 0;
}