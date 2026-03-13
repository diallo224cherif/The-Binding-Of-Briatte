#include "../include/monster.h"

Monster* create_monster(const char *name) {
    Monster *monster = (Monster*)malloc(sizeof(Monster));
    if (!monster) return NULL;

    strcpy(monster->name, name);

    // Initialisation par défaut
    monster->hpMax = 0;
    monster->shoot = 0;
    monster->ss = 0;
    monster->flight = 0;

    // Assigner les stats selon le nom (9 monstres de votre choix)
    if (strcmp(name, "Pooter") == 0 || strcmp(name, "pooter") == 0) {
        monster->hpMax = 8;
        monster->shoot = 1;
        monster->flight = 1;
    }
    else if (strcmp(name, "Dip") == 0 || strcmp(name, "dip") == 0) {
        monster->hpMax = 3;
    }
    else if (strcmp(name, "Spider") == 0 || strcmp(name, "spider") == 0) {
        monster->hpMax = 6.5;
    }
    else if (strcmp(name, "Bony") == 0 || strcmp(name, "bony") == 0) {
        monster->hpMax = 8;
        monster->shoot = 1;
    }
    else if (strcmp(name, "Vis") == 0 || strcmp(name, "vis") == 0) {
        monster->hpMax = 15;
        monster->shoot = 1;
        monster->ss = 1;
    }
    else if (strcmp(name, "Gaper") == 0 || strcmp(name, "gaper") == 0) {
        monster->hpMax = 10;
        monster->shoot = 1;
    }
    else if (strcmp(name, "Fly") == 0 || strcmp(name, "fly") == 0) {
        monster->hpMax = 2;
        monster->flight = 1;
    }
    else if (strcmp(name, "Maw") == 0 || strcmp(name, "maw") == 0) {
        monster->hpMax = 12;
        monster->shoot = 1;
        monster->ss = 1;
    }
    else if (strcmp(name, "Globin") == 0 || strcmp(name, "globin") == 0) {
        monster->hpMax = 5;
        monster->shoot = 1;
    }
    else {
        printf("Monstre inconnu. Stats par defaut.\n");
    }

    return monster;
}

void set_monster_stat(Monster *monster, const char *stat, const char *value) {
    if (strcmp(stat, "hpMax") == 0) {
        monster->hpMax = atof(value);
    }
    else if (strcmp(stat, "shoot") == 0) {
        monster->shoot = (strcmp(value, "true") == 0) ? 1 : 0;
    }
    else if (strcmp(stat, "ss") == 0) {
        monster->ss = (strcmp(value, "true") == 0) ? 1 : 0;
    }
    else if (strcmp(stat, "flight") == 0) {
        monster->flight = (strcmp(value, "true") == 0) ? 1 : 0;
    }
}

void display_monster(const Monster *monster) {
    printf("\n----------------------------------------\n");
    printf("Monstre: %s\n", monster->name);
    printf("----------------------------------------\n");
    printf("  hpMax = %.1f\n", monster->hpMax);
    printf("  shoot = %s\n", monster->shoot ? "true" : "false");
    if (monster->ss) printf("  ss = true\n");
    if (monster->flight) printf("  flight = true\n");
}

void display_all_monsters(Monster **monsters, int nb_monsters) {
    if (nb_monsters == 0) {
        printf("\nAucun monstre dans la bibliotheque.\n");
        return;
    }

    printf("\n===== BIBLIOTHEQUE DE MONSTRES (%d monstres) =====\n", nb_monsters);
    for (int i = 0; i < nb_monsters; i++) {
        display_monster(monsters[i]);
        if (i < nb_monsters - 1) {
            printf("---\n");
        }
    }
}

int delete_monster(Monster **monsters, int *nb_monsters, const char *name) {
    int index = -1;

    for (int i = 0; i < *nb_monsters; i++) {
        if (strcmp(monsters[i]->name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Erreur: Aucun monstre nomme '%s'\n", name);
        return 0;
    }

    free_monster(monsters[index]);

    for (int i = index; i < *nb_monsters - 1; i++) {
        monsters[i] = monsters[i + 1];
    }

    (*nb_monsters)--;
    printf("Monstre '%s' supprime avec succes!\n", name);
    return 1;
}

int modify_monster(Monster *monster) {
    printf("\nModification du monstre '%s'\n", monster->name);
    printf("Entrez 'stat=valeur' (ou 'fin' pour terminer):\n");
    printf("Stats possibles: hpMax, shoot, ss, flight\n");
    printf("Exemples: hpMax=10, shoot=true, ss=true\n");

    while (1) {
        char input[50];
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "fin") == 0) break;

        char *equal = strchr(input, '=');
        if (!equal) {
            printf("Format invalide. Utilisez 'stat=valeur'\n");
            continue;
        }

        *equal = '\0';
        set_monster_stat(monster, input, equal + 1);
        printf("Stat '%s' mise a %s\n", input, equal + 1);
    }

    return 1;
}

void parse_monster_line(Monster *monster, const char *line) {
    char temp[256];
    strcpy(temp, line);

    char *token = strtok(temp, " ");
    while (token != NULL) {
        if (strncmp(token, "name=", 5) == 0) {
            strcpy(monster->name, token + 5);
        }
        else {
            char *equal = strchr(token, '=');
            if (equal) {
                *equal = '\0';
                set_monster_stat(monster, token, equal + 1);
            }
        }
        token = strtok(NULL, " ");
    }
}

int save_monsters_to_file(Monster **monsters, int nb_monsters, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Erreur: Impossible de creer %s\n", filename);
        return 0;
    }

    fprintf(file, "{%d}\n", nb_monsters);

    for (int i = 0; i < nb_monsters; i++) {
        Monster *monster = monsters[i];
        fprintf(file, "name=%s hpMax=%.1f shoot=%s",
                monster->name,
                monster->hpMax,
                monster->shoot ? "true" : "false");

        if (monster->ss) fprintf(file, " ss=true");
        if (monster->flight) fprintf(file, " flight=true");

        fprintf(file, " ---\n");
    }

    fclose(file);
    printf("Sauvegarde reussie dans %s\n", filename);
    return 1;
}

int load_monsters_from_file(Monster **monsters, int *nb_monsters, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Erreur: Impossible d'ouvrir %s\n", filename);
        return 0;
    }

    char line[256];

    if (!fgets(line, sizeof(line), file)) {
        fclose(file);
        return 0;
    }

    int expected;
    if (sscanf(line, "{%d}", &expected) != 1) {
        printf("Erreur: Format de fichier invalide\n");
        fclose(file);
        return 0;
    }

    *nb_monsters = 0;

    while (fgets(line, sizeof(line), file) && *nb_monsters < expected) {
        line[strcspn(line, "\n")] = 0;

        char *separator = strstr(line, "---");
        if (separator) {
            *separator = '\0';
        }

        Monster *monster = create_monster("");
        parse_monster_line(monster, line);
        monsters[(*nb_monsters)++] = monster;
    }

    fclose(file);
    printf("Chargement reussi: %d monstres charges depuis %s\n", *nb_monsters, filename);
    return 1;
}

void free_monster(Monster *monster) {
    if (monster) {
        free(monster);
    }
}