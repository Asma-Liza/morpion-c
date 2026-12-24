/*
    Morpion en langage C
    GRAINE Asma et DIAL Liza
    Bachelor 1 Intelligence artificielle - ECE Paris
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

/* Bonus : allume les couleurs dans le terminal Windows. */
void activerCouleurs(void)
{
#ifdef _WIN32
    HANDLE sortie = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(sortie, &mode))
    {
        SetConsoleMode(sortie, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}
/* Met toutes les cases de la grille a vide. */
void initialiserGrille(char grille[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            grille[i][j] = ' ';
        }
    }
}
/* Affiche la grille avec les numeros de colonnes et de lignes. */
/* Bonus : X en mauve et O en jaune. */
void afficherGrille(char grille[3][3])
{
    printf("\n    1   2   3\n");
    for (int i = 0; i < 3; i++)
    {
        printf("  +---+---+---+\n");
        printf("%d |", i + 1);
        for (int j = 0; j < 3; j++)
        {
            if (grille[i][j] == 'X')
            {
                printf(" \033[35mX\033[0m |");
            }
            else if (grille[i][j] == 'O')
            {
                printf(" \033[33mO\033[0m |");
            }
            else
            {
                printf("   |");
            }
        }
        printf("\n");
    }
    printf("  +---+---+---+\n\n");
}

/* Affiche la grille finale avec l'alignement gagnant en vert. */
void afficherGrilleGagnante(char grille[3][3], char symbole)
{
    int gagnante[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};

    for (int i = 0; i < 3; i++)
    {
        if (grille[i][0] == symbole &&
            grille[i][1] == symbole &&
            grille[i][2] == symbole)
        {
            gagnante[i][0] = 1;
            gagnante[i][1] = 1;
            gagnante[i][2] = 1;
        }

        if (grille[0][i] == symbole &&
            grille[1][i] == symbole &&
            grille[2][i] == symbole)
        {
            gagnante[0][i] = 1;
            gagnante[1][i] = 1;
            gagnante[2][i] = 1;
        }
    }

    if (grille[0][0] == symbole &&
        grille[1][1] == symbole &&
        grille[2][2] == symbole)
    {
        gagnante[0][0] = 1;
        gagnante[1][1] = 1;
        gagnante[2][2] = 1;
    }

    if (grille[0][2] == symbole &&
        grille[1][1] == symbole &&
        grille[2][0] == symbole)
    {
        gagnante[0][2] = 1;
        gagnante[1][1] = 1;
        gagnante[2][0] = 1;
    }

    printf("\n    1   2   3\n");
    for (int i = 0; i < 3; i++)
    {
        printf("  +---+---+---+\n");
        printf("%d |", i + 1);
        for (int j = 0; j < 3; j++)
        {
            if (gagnante[i][j])
            {
                printf("\033[42m %c \033[0m|", grille[i][j]);
            }
            else if (grille[i][j] == 'X')
            {
                printf(" \033[35mX\033[0m |");
            }
            else if (grille[i][j] == 'O')
            {
                printf(" \033[33mO\033[0m |");
            }
            else
            {
                printf("   |");
            }
        }
        printf("\n");
    }
    printf("  +---+---+---+\n\n");
}

/* Demande un nom en un seul mot et refuse un nom vide. */
void lireNom(char nom[50], const char *message)
{
    while (1)
    {
        printf("%s", message);

        if (fgets(nom, 50, stdin) == NULL)
        {
            nom[0] = '\0';
            return;
        }

        nom[strcspn(nom, "\n")] = '\0';

        char *espace = strchr(nom, ' ');
        if (espace != NULL)
        {
            *espace = '\0';
        }

        if (nom[0] != '\0')
        {
            return;
        }

        printf("Erreur : le nom ne peut pas etre vide.\n");
    }
}
/* Demande une coordonnee entre 1 et 3 et refuse les erreurs. */
int lireCoordonnee(const char *message)
{
    char ligne[100];

    while (1)
    {
        printf("%s", message);

        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
        {
            exit(0);
        }

        char *fin;
        long valeur = strtol(ligne, &fin, 10);

        while (*fin == ' ' || *fin == '\t')
        {
            fin++;
        }

        if (fin != ligne && (*fin == '\n' || *fin == '\0') &&
            valeur >= 1 && valeur <= 3)
        {
            return (int)valeur;
        }

        printf("Erreur : tape un nombre entier entre 1 et 3.\n");
    }
}
/* Verifie les 8 alignements : 3 lignes, 3 colonnes, 2 diagonales. */
int verifierVictoire(char grille[3][3], char symbole)
{
    for (int i = 0; i < 3; i++)
    {
        if (grille[i][0] == symbole &&
            grille[i][1] == symbole &&
            grille[i][2] == symbole)
        {
            return 1;
        }

        if (grille[0][i] == symbole &&
            grille[1][i] == symbole &&
            grille[2][i] == symbole)
        {
            return 1;
        }
    }

    if (grille[0][0] == symbole &&
        grille[1][1] == symbole &&
        grille[2][2] == symbole)
    {
        return 1;
    }

    if (grille[0][2] == symbole &&
        grille[1][1] == symbole &&
        grille[2][0] == symbole)
    {
        return 1;
    }

    return 0;
}
/* Ordinateur V2 : gagner, bloquer, centre, coin, puis hasard. */
void jouerCoupOrdinateur(char grille[3][3])
{
    int x;
    int y;

    /* 1. Gagner si possible */
    for (y = 0; y < 3; y++)
    {
        for (x = 0; x < 3; x++)
        {
            if (grille[y][x] == ' ')
            {
                grille[y][x] = 'O';
                if (verifierVictoire(grille, 'O'))
                {
                    return;
                }
                grille[y][x] = ' ';
            }
        }
    }

    /* 2. Bloquer le joueur si possible */
    for (y = 0; y < 3; y++)
    {
        for (x = 0; x < 3; x++)
        {
            if (grille[y][x] == ' ')
            {
                grille[y][x] = 'X';
                if (verifierVictoire(grille, 'X'))
                {
                    grille[y][x] = 'O';
                    return;
                }
                grille[y][x] = ' ';
            }
        }
    }

    /* 3. Prendre le centre */
    if (grille[1][1] == ' ')
    {
        grille[1][1] = 'O';
        return;
    }

    /* 4. Prendre un coin libre */
    int coins[4][2] = {{0, 0}, {0, 2}, {2, 0}, {2, 2}};
    for (int i = 0; i < 4; i++)
    {
        y = coins[i][0];
        x = coins[i][1];
        if (grille[y][x] == ' ')
        {
            grille[y][x] = 'O';
            return;
        }
    }

    /* 5. Sinon, jouer au hasard dans une case libre */
    do
    {
        x = rand() % 3;
        y = rand() % 3;
    } while (grille[y][x] != ' ');

    grille[y][x] = 'O';
}
int main(void)
{
    activerCouleurs();
    int choix = 0;
    char ligne[100];
    char grille[3][3];
    char nom1[50];
    char nom2[50];

    srand(time(NULL));

    while (choix != 3)
    {
        printf("=============================\n");
        printf("           MORPION\n");
        printf("=============================\n");
        printf("1. Joueur contre joueur\n");
        printf("2. Joueur contre ordinateur\n");
        printf("3. Quitter\n");
        printf("\nVotre choix : ");

        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
        {
            break;
        }

        char *fin;
        long valeur = strtol(ligne, &fin, 10);

        while (*fin == ' ' || *fin == '\t')
        {
            fin++;
        }

        if (fin == ligne || (*fin != '\n' && *fin != '\0'))
        {
            printf("Erreur : choix invalide, reessayez.\n\n");
            continue;
        }

        choix = (int)valeur;

        if (choix == 1)
        {
            lireNom(nom1, "Nom du joueur 1 (X) : ");
            lireNom(nom2, "Nom du joueur 2 (O) : ");

            initialiserGrille(grille);
            afficherGrille(grille);

            int joueurActuel = rand() % 2;
            printf("%s commence !\n\n",
                   joueurActuel == 0 ? nom1 : nom2);
            for (int tour = 0; tour < 9; tour++)
            {
                char symbole = joueurActuel == 0 ? 'X' : 'O';
                const char *nomActuel = joueurActuel == 0 ? nom1 : nom2;
                int x;
                int y;

                while (1)
                {
                    printf("Au tour de %s (%c)\n", nomActuel, symbole);
                    x = lireCoordonnee("Colonne X (1-3) : ");
                    y = lireCoordonnee("Ligne Y (1-3) : ");

                    if (grille[y - 1][x - 1] == ' ')
                    {
                        break;
                    }

                    printf("Erreur : cette case est deja prise.\n\n");
                }

                grille[y - 1][x - 1] = symbole;
                if (verifierVictoire(grille, symbole))
                {
                    afficherGrilleGagnante(grille, symbole);
                    printf("%s gagne !\n\n", nomActuel);
                    break;
                }

                afficherGrille(grille);

                if (tour == 8)
                {
                    printf("Match nul !\n\n");
                    break;
                }

                joueurActuel = 1 - joueurActuel;
            }
        }

        else if (choix == 2)
        {
            lireNom(nom1, "Votre nom (X) : ");
            strcpy(nom2, "Ordinateur");

            initialiserGrille(grille);
            afficherGrille(grille);

            int joueurActuel = rand() % 2;
            printf("%s commence !\n\n",
                   joueurActuel == 0 ? nom1 : nom2);

            for (int tour = 0; tour < 9; tour++)
            {
                char symbole = joueurActuel == 0 ? 'X' : 'O';
                const char *nomActuel = joueurActuel == 0 ? nom1 : nom2;

                if (joueurActuel == 0)
                {
                    int x;
                    int y;

                    while (1)
                    {
                        printf("Au tour de %s (%c)\n", nomActuel, symbole);
                        x = lireCoordonnee("Colonne X (1-3) : ");
                        y = lireCoordonnee("Ligne Y (1-3) : ");

                        if (grille[y - 1][x - 1] == ' ')
                        {
                            break;
                        }

                        printf("Erreur : cette case est deja prise.\n\n");
                    }

                    grille[y - 1][x - 1] = symbole;
                }
                else
                {
                    printf("Au tour de l'ordinateur (O)\n");
                    jouerCoupOrdinateur(grille);
                }

                if (verifierVictoire(grille, symbole))
                {
                    afficherGrilleGagnante(grille, symbole);
                    printf("%s gagne !\n\n", nomActuel);
                    break;
                }

                afficherGrille(grille);

                if (tour == 8)
                {
                    printf("Match nul !\n\n");
                    break;
                }

                joueurActuel = 1 - joueurActuel;
            }
        }
        else if (choix == 3)
        {
            printf("Au revoir !\n");
        }
        else
        {
            printf("Erreur : choix invalide, reessayez.\n\n");
        }
    }

    return 0;
}