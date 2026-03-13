#include "../include/item.h"

Item* create_item(const char *name) {
    Item *item = (Item*)malloc(sizeof(Item));
    if (!item) return NULL;

    strcpy(item->name, name);

    // Initialisation par défaut
    item->hpMax = 0;
    item->shield = 0;
    item->dmg = 0;
    item->ps = 0;
    item->ss = 0;
    item->flight = 0;

    printf("\n========================================\n");
    printf("Creation de l'objet: %s\n", name);
    printf("========================================\n");

    // Liste complète des objets du sujet
    if (strcmp(name, "<3") == 0) {
        printf("hpMax: ");
        scanf("%f", &item->hpMax);
        getchar();
    }
    else if (strcmp(name, "Snack") == 0 || strcmp(name, "snack") == 0) {
        printf("hpMax: ");
        scanf("%f", &item->hpMax);
        getchar();
    }
    else if (strcmp(name, "Launch") == 0 || strcmp(name, "launch") == 0) {
        printf("hpMax: ");
        scanf("%f", &item->hpMax);
        getchar();
    }
    else if (strcmp(name, "Black Lotus") == 0 || strcmp(name, "black lotus") == 0) {
        printf("hpMax: ");
        scanf("%f", &item->hpMax);
        getchar();
        printf("shield: ");
        scanf("%d", &item->shield);
        getchar();
    }
    else if (strcmp(name, "Bucket of Lard") == 0 || strcmp(name, "bucket of lard") == 0) {
        printf("hpMax: ");
        scanf("%f", &item->hpMax);
        getchar();
        printf("dmg: ");
        scanf("%f", &item->dmg);
        getchar();
    }
    else if (strcmp(name, "Champion Belt") == 0 || strcmp(name, "champion belt") == 0) {
        printf("dmg: ");
        scanf("%f", &item->dmg);
        getchar();
    }
    else if (strcmp(name, "Blood of the Martyr") == 0 || strcmp(name, "blood of the martyr") == 0) {
        printf("dmg: ");
        scanf("%f", &item->dmg);
        getchar();
    }
    else if (strcmp(name, "Cat-O-Nine-Tails") == 0 || strcmp(name, "cat-o-nine-tails") == 0) {
        printf("dmg: ");
        scanf("%f", &item->dmg);
        getchar();
    }
    else if (strcmp(name, "Ceremonial Robes") == 0 || strcmp(name, "ceremonial robes") == 0) {
        printf("shield: ");
        scanf("%d", &item->shield);
        getchar();
        printf("dmg: ");
        scanf("%f", &item->dmg);
        getchar();
    }
    else if (strcmp(name, "Cupid's Arrow") == 0 || strcmp(name, "cupid's arrow") == 0) {
        char val[10];
        printf("ps (true/false): ");
        fgets(val, sizeof(val), stdin);
        val[strcspn(val, "\n")] = 0;
        item->ps = (strcmp(val, "true") == 0) ? 1 : 0;
    }
    else if (strcmp(name, "Dead Dove") == 0 || strcmp(name, "dead dove") == 0) {
        char val[10];
        printf("ss (true/false): ");
        fgets(val, sizeof(val), stdin);
        val[strcspn(val, "\n")] = 0;
        item->ss = (strcmp(val, "true") == 0) ? 1 : 0;

        printf("flight (true/false): ");
        fgets(val, sizeof(val), stdin);
        val[strcspn(val, "\n")] = 0;
        item->flight = (strcmp(val, "true") == 0) ? 1 : 0;
    }
    else if (strcmp(name, "Dead Onion") == 0 || strcmp(name, "dead onion") == 0) {
        char val[10];
        printf("ps (true/false): ");
        fgets(val, sizeof(val), stdin);
        val[strcspn(val, "\n")] = 0;
        item->ps = (strcmp(val, "true") == 0) ? 1 : 0;

        printf("ss (true/false): ");
        fgets(val, sizeof(val), stdin);
        val[strcspn(val, "\n")] = 0;
        item->ss = (strcmp(val, "true") == 0) ? 1 : 0;
    }
    else if (strcmp(name, "Growth Hormones") == 0 || strcmp(name, "growth hormones") == 0) {
        printf("dmg: ");
        scanf("%f", &item->dmg);
        getchar();
    }
    else if (strcmp(name, "Holy Grail") == 0 || strcmp(name, "holy grail") == 0) {
        printf("hpMax: ");
        scanf("%f", &item->hpMax);
        getchar();

        char val[10];
        printf("flight (true/false): ");
        fgets(val, sizeof(val), stdin);
        val[strcspn(val, "\n")] = 0;
        item->flight = (strcmp(val, "true") == 0) ? 1 : 0;
    }
    else if (strcmp(name, "Magic Mushroom") == 0 || strcmp(name, "magic mushroom") == 0) {
        printf("hpMax: ");
        scanf("%f", &item->hpMax);
        getchar();
        printf("shield: ");
        scanf("%d", &item->shield);
        getchar();
        printf("dmg: ");
        scanf("%f", &item->dmg);
        getchar();
    }
    else if (strcmp(name, "Meat!") == 0 || strcmp(name, "meat!") == 0) {
        printf("hpMax: ");
        scanf("%f", &item->hpMax);
        getchar();
        printf("dmg: ");
        scanf("%f", &item->dmg);
        getchar();
    }
    else if (strcmp(name, "Ouija Board") == 0 || strcmp(name, "ouija board") == 0) {
        char val[10];
        printf("ss (true/false): ");
        fgets(val, sizeof(val), stdin);
        val[strcspn(val, "\n")] = 0;
        item->ss = (strcmp(val, "true") == 0) ? 1 : 0;
    }
    else if (strcmp(name, "Pentagram") == 0 || strcmp(name, "pentagram") == 0) {
        printf("dmg: ");
        scanf("%f", &item->dmg);
        getchar();
    }
    else if (strcmp(name, "Raw Liver") == 0 || strcmp(name, "raw liver") == 0) {
        printf("hpMax: ");
        scanf("%f", &item->hpMax);
        getchar();
    }
    else if (strcmp(name, "Spirit of the Night") == 0 || strcmp(name, "spirit of the night") == 0) {
        char val[10];
        printf("ss (true/false): ");
        fgets(val, sizeof(val), stdin);
        val[strcspn(val, "\n")] = 0;
        item->ss = (strcmp(val, "true") == 0) ? 1 : 0;

        printf("flight (true/false): ");
        fgets(val, sizeof(val), stdin);
        val[strcspn(val, "\n")] = 0;
        item->flight = (strcmp(val, "true") == 0) ? 1 : 0;
    }
    else {
        printf("Objet inconnu. Aucune stat demande.\n");
    }

    return item;
}


void set_item_stat(Item *item, const char *stat, const char *value) {
    if (strcmp(stat, "hpMax") == 0) {
        item->hpMax = atof(value);
    }
    else if (strcmp(stat, "shield") == 0) {
        item->shield = atoi(value);
    }
    else if (strcmp(stat, "dmg") == 0) {
        item->dmg = atof(value);
    }
    else if (strcmp(stat, "ps") == 0) {
        item->ps = (strcmp(value, "true") == 0) ? 1 : 0;
    }
    else if (strcmp(stat, "ss") == 0) {
        item->ss = (strcmp(value, "true") == 0) ? 1 : 0;
    }
    else if (strcmp(stat, "flight") == 0) {
        item->flight = (strcmp(value, "true") == 0) ? 1 : 0;
    }
}

void display_item(const Item *item) {
    printf("\n----------------------------------------\n");
    printf("Objet: %s\n", item->name);
    printf("----------------------------------------\n");

    if (item->hpMax != 0) printf("  hpMax = %.1f\n", item->hpMax);
    if (item->shield != 0) printf("  shield = %d\n", item->shield);
    if (item->dmg != 0) printf("  dmg = %.1f\n", item->dmg);
    if (item->ps) printf("  ps = true\n");
    if (item->ss) printf("  ss = true\n");
    if (item->flight) printf("  flight = true\n");
}

void display_all_items(Item **items, int nb_items) {
    if (nb_items == 0) {
        printf("\nAucun objet dans la bibliotheque.\n");
        return;
    }

    printf("\n===== BIBLIOTHEQUE D'OBJETS (%d objets) =====\n", nb_items);
    for (int i = 0; i < nb_items; i++) {
        display_item(items[i]);
        if (i < nb_items - 1) {
            printf("---\n");
        }
    }
}

int delete_item(Item **items, int *nb_items, const char *name) {
    int index = -1;

    for (int i = 0; i < *nb_items; i++) {
        if (strcmp(items[i]->name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Erreur: Aucun objet nomme '%s'\n", name);
        return 0;
    }

    free_item(items[index]);

    for (int i = index; i < *nb_items - 1; i++) {
        items[i] = items[i + 1];
    }

    (*nb_items)--;
    printf("Objet '%s' supprime avec succes!\n", name);
    return 1;
}

int modify_item(Item *item) {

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
        set_item_stat(item, input, equal + 1);
        printf("Stat '%s' mise a %s\n", input, equal + 1);
    }

    return 1;
}

void parse_item_line(Item *item, const char *line) {
    char temp[256];
    strcpy(temp, line);

    char *token = strtok(temp, " ");
    while (token != NULL) {
        if (strncmp(token, "name=", 5) == 0) {
            strcpy(item->name, token + 5);
        }
        else {
            char *equal = strchr(token, '=');
            if (equal) {
                *equal = '\0';
                set_item_stat(item, token, equal + 1);
            }
        }
        token = strtok(NULL, " ");
    }
}

int save_items_to_file(Item **items, int nb_items, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Erreur: Impossible de creer %s\n", filename);
        return 0;
    }

    fprintf(file, "{%d}\n", nb_items);

    for (int i = 0; i < nb_items; i++) {
        Item *item = items[i];
        fprintf(file, "name=%s", item->name);

        if (item->hpMax != 0) fprintf(file, " hpMax=%.1f", item->hpMax);
        if (item->shield != 0) fprintf(file, " shield=%d", item->shield);
        if (item->dmg != 0) fprintf(file, " dmg=%.1f", item->dmg);
        if (item->ps) fprintf(file, " ps=true");
        if (item->ss) fprintf(file, " ss=true");
        if (item->flight) fprintf(file, " flight=true");

        fprintf(file, " ---\n");
    }

    fclose(file);
    printf("Sauvegarde reussie dans %s\n", filename);
    return 1;
}

int load_items_from_file(Item **items, int *nb_items, const char *filename) {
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

    *nb_items = 0;

    while (fgets(line, sizeof(line), file) && *nb_items < expected) {
        line[strcspn(line, "\n")] = 0;

        char *separator = strstr(line, "---");
        if (separator) {
            *separator = '\0';
        }

        Item *item = create_item("");
        parse_item_line(item, line);
        items[(*nb_items)++] = item;
    }

    fclose(file);
    printf("Chargement reussi: %d objets charges depuis %s\n", *nb_items, filename);
    return 1;
}

void free_item(Item *item) {
    if (item) {
        free(item);
    }
}