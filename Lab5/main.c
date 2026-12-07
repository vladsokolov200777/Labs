#include <stdio.h>
#include "function.h"

#define FILE_NAME "cats.txt"

static void print_menu(void)
{
    printf("\n=== Cat cafe ===\n");
    printf("1. Show all cats\n");
    printf("2. Add a cat\n");
    printf("3. Search\n");
    printf("4. Edit a cat\n");
    printf("5. Delete a cat\n");
    printf("6. Load from file (replaces the current list)\n");
    printf("7. Save to file\n");
    printf("0. Exit\n");
}

static void menu_add(CatList *list, int *changed)
{
    char name[NAME_SIZE];
    char breed[BREED_SIZE];
    int age;

    if (!read_text("Name: ", name, NAME_SIZE)) return;
    if (!read_int("Age (0-30): ", 0, MAX_AGE, &age)) return;
    if (!read_text("Breed: ", breed, BREED_SIZE)) return;

    if (add_cat(list, name, age, breed)) {
        printf("Cat added.\n");
        *changed = 1;
    } else {
        printf("Error: not enough memory.\n");
    }
}

static void menu_search(const CatList *list)
{
    int mode;
    int found;

    printf("Search by: 1 - name, 2 - breed, 3 - age\n");
    if (!read_int("Your choice: ", 1, 3, &mode)) return;

    if (mode == 3) {
        int age;
        if (!read_int("Age: ", 0, MAX_AGE, &age)) return;
        found = search_by_age(list, age);
    } else {
        char text[NAME_SIZE];
        if (!read_text("Text to find: ", text, NAME_SIZE)) return;
        if (mode == 1) {
            found = search_by_name(list, text);
        } else {
            found = search_by_breed(list, text);
        }
    }

    if (found == 0) {
        printf("Nothing found.\n");
    }
}

static void menu_edit(CatList *list, int *changed)
{
    int id;
    int age;
    char name[NAME_SIZE];
    char breed[BREED_SIZE];

    if (!read_int("ID of the cat to edit: ", 1, MAX_ID, &id)) return;
    Cat *cat = find_cat(list, id);
    if (cat == NULL) {
        printf("Cat with ID %d not found.\n", id);
        return;
    }

    printf("Current data: ");
    print_cat(cat);
    if (!read_text("New name: ", name, NAME_SIZE)) return;
    if (!read_int("New age (0-30): ", 0, MAX_AGE, &age)) return;
    if (!read_text("New breed: ", breed, BREED_SIZE)) return;

    edit_cat(cat, name, age, breed);
    printf("Cat updated.\n");
    *changed = 1;
}

static void menu_delete(CatList *list, int *changed)
{
    int id;

    if (!read_int("ID of the cat to delete: ", 1, MAX_ID, &id)) return;
    if (delete_cat(list, id)) {
        printf("Cat deleted.\n");
        *changed = 1;
    } else {
        printf("Cat with ID %d not found.\n", id);
    }
}

static void menu_load(CatList *list, int *changed)
{
    int loaded = load_from_file(list, FILE_NAME);
    if (loaded < 0) {
        printf("Error: cannot read file %s.\n", FILE_NAME);
    } else {
        printf("Loaded cats: %d\n", loaded);
        *changed = 0;
    }
}

static void menu_save(const CatList *list, int *changed)
{
    if (save_to_file(list, FILE_NAME)) {
        printf("Saved to %s.\n", FILE_NAME);
        *changed = 0;
    } else {
        printf("Error: cannot write file %s.\n", FILE_NAME);
    }
}

int main(void)
{
    CatList list;
    int changed = 0;
    int choice = -1;

    list_init(&list);

    int loaded = load_from_file(&list, FILE_NAME);
    if (loaded < 0) {
        printf("File %s not found, starting with an empty list.\n", FILE_NAME);
    } else {
        printf("Loaded cats: %d\n", loaded);
    }

    while (choice != 0) {
        print_menu();
        if (!read_int("Your choice: ", 0, 7, &choice)) break;

        switch (choice) {
            case 1: print_cats(&list); break;
            case 2: menu_add(&list, &changed); break;
            case 3: menu_search(&list); break;
            case 4: menu_edit(&list, &changed); break;
            case 5: menu_delete(&list, &changed); break;
            case 6: menu_load(&list, &changed); break;
            case 7: menu_save(&list, &changed); break;
            default: break;
        }
    }

    if (changed) {
        char answer[10];
        if (read_text("Save changes before exit? (y/n): ", answer, sizeof(answer))
            && (answer[0] == 'y' || answer[0] == 'Y')) {
            menu_save(&list, &changed);
        }
    }

    list_free(&list);
    return 0;
}
