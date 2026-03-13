#include "room.h"
#include "item.h"
#include "monster.h"
#include <stdio.h>

#define MAX_ROOMS 50
#define MAX_ITEMS 100
#define MAX_MONSTERS 50

// Prototypes
void print_main_menu();
void room_menu(Room **rooms, int *nb_rooms);
void item_menu(Item **items, int *nb_items);
void monster_menu(Monster **monsters, int *nb_monsters);

// ========== MENU PRINCIPAL ==========
void print_main_menu() {
    printf("\n========================================\n");
    printf("  THE BINDING OF BRIATTE - EDITEUR\n");
    printf("========================================\n");
    printf("1. Editeur de SALLES (Partie I)\n");
    printf("2. Editeur d'OBJETS (Partie II)\n");
    printf("3. Editeur de MONSTRES (Partie III)\n");
    printf("4. Quitter\n");
    printf("========================================\n");
    printf("Choix: ");
}

// ========== MENU DES SALLES (PARTIE I) ==========
void print_room_menu() {
    printf("\n========================================\n");
    printf("  EDITEUR DE SALLES - PARTIE I\n");
    printf("========================================\n");
    printf("1. Creer une salle\n");
    printf("2. Afficher toutes les salles\n");
    printf("3. Modifier une salle\n");
    printf("4. Supprimer une salle\n");
    printf("5. Sauvegarder dans .rtbob\n");
    printf("6. Charger depuis .rtbob\n");
    printf("7. Retour au menu principal\n");
    printf("========================================\n");
    printf("Choix: ");
}

void print_room_help() {
    printf("\nAIDE - Caracteres autorises:\n");
    printf("  ' ' (espace) : Chemin praticable\n");
    printf("  R : Rocher (infranchissable)\n");
    printf("  G : Trou (infranchissable sans vol)\n");
    printf("  S : Pic (franchissable mais fait mal)\n");
    printf("  H : Objet de soin/bouclier\n");
    printf("  Les murs (W) et portes (D) sont fixes!\n");
}

void room_menu(Room **rooms, int *nb_rooms) {
    int choice;
    char filename[] = "salles.rtbob";

    while (1) {
        print_room_menu();
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: {
                int id, height = 9, width = 15;

                printf("ID de la salle: ");
                scanf("%d", &id);
                getchar();

                // Verifier si l'ID existe
                int exists = 0;
                for (int i = 0; i < *nb_rooms; i++) {
                    if (rooms[i]->id == id) {
                        exists = 1;
                        break;
                    }
                }

                if (exists) {
                    printf("ERREUR: Une salle avec l'ID %d existe deja!\n", id);
                    break;
                }

                printf("Dimensions personnalisees? (o/n): ");
                char rep;
                scanf("%c", &rep);
                getchar();

                if (rep == 'o' || rep == 'O') {
                    printf("Hauteur: ");
                    scanf("%d", &height);
                    printf("Largeur: ");
                    scanf("%d", &width);
                    getchar();
                }

                Room *new_room = create_room(id, height, width);
                init_room_with_doors(new_room);
                rooms[(*nb_rooms)++] = new_room;

                printf("Salle creee avec 4 portes (D)!\n");
                display_room(new_room);
                break;
            }

            case 2:
                if (*nb_rooms == 0) {
                    printf("Aucune salle a afficher.\n");
                } else {
                    for (int i = 0; i < *nb_rooms; i++) {
                        display_room(rooms[i]);
                    }
                }
                break;

            case 3: {
                if (*nb_rooms == 0) {
                    printf("Aucune salle a modifier.\n");
                    break;
                }

                int id, x, y;
                char c;

                printf("ID de la salle a modifier: ");
                scanf("%d", &id);
                getchar();

                Room *target = NULL;
                for (int i = 0; i < *nb_rooms; i++) {
                    if (rooms[i]->id == id) {
                        target = rooms[i];
                        break;
                    }
                }

                if (!target) {
                    printf("Salle non trouvee!\n");
                    break;
                }

                print_room_help();
                display_room(target);

                printf("Coordonnees (ligne colonne): ");
                scanf("%d %d", &x, &y);
                getchar();

                printf("Nouveau caractere: ");
                scanf("%c", &c);
                getchar();

                modify_cell(target, x, y, c);
                display_room(target);
                break;
            }

            case 4: {
                if (*nb_rooms == 0) {
                    printf("Aucune salle a supprimer.\n");
                    break;
                }

                int id;
                printf("ID de la salle a supprimer: ");
                scanf("%d", &id);
                getchar();

                delete_room(rooms, nb_rooms, id);
                break;
            }

            case 5:
                if (*nb_rooms == 0) {
                    printf("Aucune salle a sauvegarder.\n");
                    break;
                }
                save_rooms(rooms, *nb_rooms, filename);
                break;

            case 6:
                // Liberer les anciennes salles
                for (int i = 0; i < *nb_rooms; i++) {
                    free_room(rooms[i]);
                }
                *nb_rooms = 0;

                load_rooms(rooms, nb_rooms, filename);
                break;

            case 7:
                return;  // Retour au menu principal

            default:
                printf("Choix invalide!\n");
        }
    }
}

// ========== MENU DES OBJETS (PARTIE II) ==========
void print_item_menu() {
    printf("\n========================================\n");
    printf("  EDITEUR D'OBJETS - PARTIE II\n");
    printf("========================================\n");
    printf("1. Creer un objet\n");
    printf("2. Afficher tous les objets\n");
    printf("3. Modifier un objet\n");
    printf("4. Supprimer un objet\n");
    printf("5. Sauvegarder dans .itbob\n");
    printf("6. Charger depuis .itbob\n");
    printf("7. Retour au menu principal\n");
    printf("========================================\n");
    printf("Choix: ");
}


void item_menu(Item **items, int *nb_items) {
    int choice;
    char filename[] = "objets.itbob";

    while (1) {
        print_item_menu();
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: {
                char name[50];

                printf("Nom de l'objet: ");
                fgets(name, sizeof(name), stdin);
                // Enlever le \n
                name[strcspn(name, "\n")] = 0;

                // Verifier si le nom existe
                int exists = 0;
                for (int i = 0; i < *nb_items; i++) {
                    if (strcmp(items[i]->name, name) == 0) {
                        exists = 1;
                        break;
                    }
                }

                if (exists) {
                    printf("ERREUR: Un objet '%s' existe deja!\n", name);
                    break;
                }

                Item *new_item = create_item(name);
                items[(*nb_items)++] = new_item;

                printf("Objet '%s' cree!\n", name);
                //modify_item(new_item);
                display_item(new_item);
                break;
            }

            case 2:
                display_all_items(items, *nb_items);
                break;

            case 3: {
                if (*nb_items == 0) {
                    printf("Aucun objet a modifier.\n");
                    break;
                }

                char name[50];

                printf("Nom de l'objet a modifier: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                Item *target = NULL;
                for (int i = 0; i < *nb_items; i++) {
                    if (strcmp(items[i]->name, name) == 0) {
                        target = items[i];
                        break;
                    }
                }

                if (!target) {
                    printf("Objet '%s' non trouve!\n", name);
                    break;
                }

                printf("Modification de l'objet '%s':\n", name);
                modify_item(target);
                display_item(target);
                break;
            }

            case 4: {
                if (*nb_items == 0) {
                    printf("Aucun objet a supprimer.\n");
                    break;
                }

                char name[50];

                printf("Nom de l'objet a supprimer: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                delete_item(items, nb_items, name);
                break;
            }

            case 5:
                if (*nb_items == 0) {
                    printf("Aucun objet a sauvegarder.\n");
                    break;
                }
                save_items_to_file(items, *nb_items, filename);
                break;

            case 6:
                // Liberer les anciens objets
                for (int i = 0; i < *nb_items; i++) {
                    free_item(items[i]);
                }
                *nb_items = 0;

                load_items_from_file(items, nb_items, filename);
                break;

            case 7:
                return;  // Retour au menu principal

            default:
                printf("Choix invalide!\n");
        }
    }
}
// ============= MENU DES MONSTRES (PARTIE III) ==========
void print_monster_menu() {
    printf("\n========================================\n");
    printf("  EDITEUR DE MONSTRES - PARTIE III\n");
    printf("========================================\n");
    printf("1. Creer un monstre\n");
    printf("2. Afficher tous les monstres\n");
    printf("3. Modifier un monstre\n");
    printf("4. Supprimer un monstre\n");
    printf("5. Sauvegarder dans .mtbob\n");
    printf("6. Charger depuis .mtbob\n");
    printf("7. Retour au menu principal\n");
    printf("========================================\n");
    printf("Choix: ");
}
void monster_menu(Monster **monsters, int *nb_monsters) {
    int choice;
    char filename[] = "monstres.mtbob";

    while (1) {
        print_monster_menu();
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: {
                char name[50];
                printf("Nom du monstre: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                // Vérifier si le nom existe
                int exists = 0;
                for (int i = 0; i < *nb_monsters; i++) {
                    if (strcmp(monsters[i]->name, name) == 0) {
                        exists = 1;
                        break;
                    }
                }

                if (exists) {
                    printf("ERREUR: Un monstre '%s' existe deja!\n", name);
                    break;
                }

                Monster *new_monster = create_monster(name);
                monsters[(*nb_monsters)++] = new_monster;

                printf("Monstre '%s' cree avec ses stats par defaut!\n", name);
                display_monster(new_monster);
                break;
            }

            case 2:
                display_all_monsters(monsters, *nb_monsters);
                break;

            case 3: {
                if (*nb_monsters == 0) {
                    printf("Aucun monstre a modifier.\n");
                    break;
                }

                char name[50];
                printf("Nom du monstre a modifier: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                Monster *target = NULL;
                for (int i = 0; i < *nb_monsters; i++) {
                    if (strcmp(monsters[i]->name, name) == 0) {
                        target = monsters[i];
                        break;
                    }
                }

                if (!target) {
                    printf("Monstre '%s' non trouve!\n", name);
                    break;
                }

                modify_monster(target);
                display_monster(target);
                break;
            }

            case 4: {
                if (*nb_monsters == 0) {
                    printf("Aucun monstre a supprimer.\n");
                    break;
                }

                char name[50];
                printf("Nom du monstre a supprimer: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                delete_monster(monsters, nb_monsters, name);
                break;
            }

            case 5:
                if (*nb_monsters == 0) {
                    printf("Aucun monstre a sauvegarder.\n");
                    break;
                }
                save_monsters_to_file(monsters, *nb_monsters, filename);
                break;

            case 6:
                for (int i = 0; i < *nb_monsters; i++) {
                    free_monster(monsters[i]);
                }
                *nb_monsters = 0;
                load_monsters_from_file(monsters, nb_monsters, filename);
                break;

            case 7:
                return;

            default:
                printf("Choix invalide!\n");
        }
    }
}

// ========== MAIN PRINCIPAL ==========
int main() {
    Room *rooms[MAX_ROOMS];
    Item *items[MAX_ITEMS];
    Monster *monsters[MAX_MONSTERS];

    int nb_rooms = 0;
    int nb_items = 0;
    int nb_monsters = 0;
    int choice;

    printf("\n THE BINDING OF BRIATTE - EDITEUR COMPLET \n");

    while (1) {
        print_main_menu();
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                room_menu(rooms, &nb_rooms);
                break;

            case 2:
                item_menu(items, &nb_items);
                break;

            case 3:
                monster_menu(monsters, &nb_monsters);
                break;

            case 4:
                printf("\nLiberation de la memoire...\n");

                // Liberer les salles
                for (int i = 0; i < nb_rooms; i++) {
                    free_room(rooms[i]);
                }

                // Liberer les objets
                for (int i = 0; i < nb_items; i++) {
                    free_item(items[i]);
                }

                printf("Au revoir !\n");
                return 0;

            default:
                printf("Choix invalide!\n");
        }
    }
    
    return 0;
}