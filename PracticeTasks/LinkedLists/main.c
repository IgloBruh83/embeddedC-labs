#include <stdio.h>
#include <stdlib.h>

typedef struct Book {
    const char *title;
    double price;
    int pages;
    const char *language;
    int weight_g;
    int year;
    struct Book *next;
} Book;

static void free_list(Book *head)
{
    while (head != NULL) {
        Book *next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    // Sample prices and physical specifications for the exercise.
    const Book books[] = {
        {"Harry Potter and the Philosopher's Stone", 10.99, 223, "English", 320, 1997, NULL},
        {"Harry Potter and the Chamber of Secrets", 11.99, 251, "English", 350, 1998, NULL},
        {"Harry Potter and the Prisoner of Azkaban", 12.99, 317, "English", 420, 1999, NULL},
        {"Harry Potter and the Goblet of Fire", 15.99, 636, "English", 780, 2000, NULL},
        {"Harry Potter and the Order of the Phoenix", 17.99, 766, "English", 940, 2003, NULL},
        {"Harry Potter and the Half-Blood Prince", 15.99, 607, "English", 750, 2005, NULL},
        {"Harry Potter and the Deathly Hallows", 16.99, 607, "English", 760, 2007, NULL}
    };

    Book *head = NULL;
    Book *tail = NULL;
    for (size_t i = 0; i < sizeof books / sizeof books[0]; ++i) {
        Book *node = malloc(sizeof *node);
        if (node == NULL) {
            free_list(head);
            fprintf(stderr, "Cannot allocate memory for a book.\n");
            return 1;
        }
        *node = books[i];
        if (tail == NULL) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }

    printf("%-42s %6s %5s %-8s %5s %4s\n",
           "Title", "USD", "Pages", "Language", "Grams", "Year");
    for (const Book *book = head; book != NULL; book = book->next) {
        printf("%-42s %6.2f %5d %-8s %5d %4d\n", book->title, book->price,
               book->pages, book->language, book->weight_g, book->year);
    }

    free_list(head);
    return 0;
}
