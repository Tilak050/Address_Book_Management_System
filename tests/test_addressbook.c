#include "../addressbook.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CHECK(condition, message) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL: %s (line %d)\n", message, __LINE__); \
        return 1; \
    } \
    printf("PASS: %s\n", message); \
} while (0)

int main(void)
{
    struct AddressBook book = {0};
    struct AddressBook loaded = {0};
    const char *db_path = "tests/test_contacts.csv";
    FILE *fp;

    CHECK(name_verify("Tilak") == 0, "accepts a valid capitalized name");
    CHECK(name_verify("tilak") != 0, "rejects a lowercase first letter");
    CHECK(name_verify("Tilak5") != 0, "rejects digits in a name");

    CHECK(mobile_verify("9876543210") == 0, "accepts a valid 10-digit mobile number");
    CHECK(mobile_verify("5876543210") != 0, "rejects a mobile number not starting 6-9");
    CHECK(mobile_verify("987654321") != 0, "rejects a short mobile number");
    CHECK(mobile_verify("98765abc10") != 0, "rejects non-numeric mobile characters");

    CHECK(gmail_verify("tilak@example.com") == 0, "accepts the project's supported email format");
    CHECK(gmail_verify("tilakexample.com") != 0, "rejects an email without @");
    CHECK(gmail_verify("tilak@example.org") != 0, "rejects an unsupported email suffix");

    strcpy(book.contact[0].Name, "Aarav");
    strcpy(book.contact[0].Phone, "9876543210");
    strcpy(book.contact[0].Email, "aarav@example.com");
    strcpy(book.contact[1].Name, "Diya");
    strcpy(book.contact[1].Phone, "9123456780");
    strcpy(book.contact[1].Email, "diya@example.com");
    book.contactCount = 2;

    push_data_to_file(&book, (char *)db_path);
    fp = fopen(db_path, "r");
    CHECK(fp != NULL, "writes the contact database to CSV");
    fclose(fp);

    pull_file_data(&loaded, (char *)db_path);
    CHECK(loaded.contactCount == 2, "loads both contacts from CSV");
    CHECK(strcmp(loaded.contact[0].Name, "Aarav") == 0, "restores the first contact name");
    CHECK(strcmp(loaded.contact[1].Email, "diya@example.com") == 0, "restores the second contact email");

    remove(db_path);
    puts("\nAll Address Book tests passed.");
    return 0;
}
