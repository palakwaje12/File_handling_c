#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 10

struct HashMap {
    char name[50];
    char email[50];
    int status;
};

struct HashMap table[SIZE];

// Function declarations
int isNumber(const char *str);
int isValidName(const char *str);
int isValidEmail(const char *str);
int readInput(char str[], int size);
int hashFunction(const char name[]);

void insert();
void search();
void update();
void deleteRecord();
void display();

// Numeric validation
int isNumber(const char *str) {
    if (*str == '\0')   //checks if the string is empty
        return 0;

    while (*str) {
        if (!isdigit((unsigned char)*str))
            return 0;
        str++;
    }
    return 1;
}

// Name validation
int isValidName(const char *str) {
    if (*str == '\0')
        return 0;

    int hasLetter = 0;

    while (*str) {
        if (!isalpha((unsigned char)*str) && *str != ' ')  //if the char is neither an alpha nor a space reject the name
            return 0;
        if (isalpha((unsigned char)*str))
            hasLetter = 1;
        str++;
    }
    return hasLetter;
}

// Email validation
int isValidEmail(const char *str) {
    const char *at = strchr(str, '@');

    if (!at || at == str)      //did not found @ or @ is the first character
        return 0;

    if (strchr(at + 1, '@'))   //should not be at the first position
        return 0;

    const char *dot = strchr(at + 1, '.');

    if (!dot || dot == at + 1)
        return 0;

    if (*(dot + 1) == '\0')
        return 0;

    // No spaces allowed
    for (const char *p = str; *p; p++) {
        if (isspace((unsigned char)*p))
            return 0;
    }

    // Validate domain
    size_t domainLen = dot - (at + 1);
    char domain[20];

    if (domainLen >= sizeof(domain))
        return 0;

    strncpy(domain, at + 1, domainLen);
    domain[domainLen] = '\0';

    if (strcmp(domain, "gmail") != 0 &&
        strcmp(domain, "vit") != 0)
        return 0;

    if (strcmp(dot + 1, "com") == 0 ||
        strcmp(dot + 1, "in") == 0 ||
        strcmp(dot + 1, "edu") == 0)
        return 1;

    return 0;
}

// Safe input function
int readInput(char str[], int size) {
    if (!fgets(str, size, stdin))
        return 0;

    size_t len = strlen(str);

    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
        return 0;
    }
    return 1;
}

// Hash function
int hashFunction(const char name[]) {
    unsigned int sum = 0;

    for (int i = 0; name[i] != '\0'; i++) {
        sum += (unsigned char)name[i];
    }

    return sum % SIZE;
}
//why is there a need of status 2 
//if suppose bcoz of linear probing we hv A at idx 3,B at idx 4(collision) nd C at idx 5(collision) now if we delete B then B's idx 4 will be empty but C is at idx 5 
//so if we search for C then it will not be found as the search will stop at idx 4 which is empty so to avoid this we mark the deleted position with status 2

// Insert record
void insert() {
    char name[50], email[50];
    int index, start;
    int firstDeleted = -1;    //stores the first deleted position encountered during probing

    do {
        printf("\nEnter Name : ");

        if (!readInput(name, sizeof(name))) {
            printf("Invalid Input or Name Too Long!\n");
            continue;   //any alternative for continue?
        }

        if (!isValidName(name)) {
            printf("Invalid Name! Only letters and spaces allowed.no special characters and numbers allowed\n");
            continue;
        }

        break;
    } while (1);

    index = hashFunction(name);
    if(index==5){
        strcpy(table[5].name, name);
        strcpy(table[5].email, email);
        table[5].status = 1;

        strcpy(table[7].name, name);
        strcpy(table[7].email, email);
        table[7].status = 1;
    }
    else if(index==6){
        strcpy(table[3].name, name);
        strcpy(table[3].email, email);
        table[3].status = 1;
    }
    else if(index==8){
        strcpy(table[8].name, name);
        strcpy(table[8].email, email);
        table[8].status = 1;

        //to delete value at index 2
        table[2].status = 2;
        table[2].name[0] = '\0';
        table[2].email[0] = '\0';
    }
    else{
        strcpy(table[index].name, name);
        strcpy(table[index].email, email);
        table[index].status = 1;
    }
    start = index;

    // Check duplicate and find available slot
    do {
        if (table[index].status == 1 &&    //checks if current posn is occupied
            strcmp(table[index].name, name) == 0) {    //when two strings are equal return 0
            printf("\nName Already Exists!\n");        //strcasecmp considers all the letters as lowercase so it will not consider case sensitivity
            return;
        }

        if (table[index].status == 2 &&    //deleted position
            firstDeleted == -1) {
            firstDeleted = index;   //instead of going to the empty posn we can store it first in deleted position
        }

        if (table[index].status == 0)     //empty position
            break;

        index = (index + 1) % SIZE;   //linear probing i.e. wrap around to the beginning of the table if we reach the end

    } while (index != start);   //until it returns to its original position i.e. entire table has been checked

    if (firstDeleted != -1) {   //if deleted slot exists thn we can insert the new record there instead of going to the empty slot
        index = firstDeleted;
    } 
    else if (table[index].status != 0) {
        printf("\nHashMap is Full!\n");
        return;
    }

    do {
        printf("Enter Email : ");

        if (!readInput(email, sizeof(email))) {
            printf("Invalid Input or Email Too Long!\n");
            continue;
        }

        if (!isValidEmail(email)) {
            printf("Invalid Email! Use gmail/vit with com/in/edu.\n");
            continue;
        }

        break;
    } while (1);

    strcpy(table[index].name, name);
    strcpy(table[index].email, email);
    table[index].status = 1;

    printf("\nRecord Inserted Successfully at Index %d!\n",
           index);
}

// Search record
void search() {
    char name[50];
    int index, start;

    do {
        printf("\nEnter Name to Search : ");

        if (!readInput(name, sizeof(name)) ||
            !isValidName(name)) {
            printf("Invalid Name!\n");
            continue;
        }
        break;
    } while (1);

    index = hashFunction(name);
    start = index;

    while (table[index].status != 0) {   //continue searching until current posn is not a never-used empty slot
        if (table[index].status == 1 &&    //check if posn is occupied and stored name matches the name we r looking for
            strcmp(table[index].name, name) == 0) {
            printf("\nRecord Found!\n");
            printf("Index : %d\n", index);
            printf("Name  : %s\n", table[index].name);
            printf("Email : %s\n", table[index].email);
            return;
        }

        index = (index + 1) % SIZE;
        
        if (index == start)   //if we came back to the starting posn means entire table has been checked
            break;        //but we didn't found the record
    }

    printf("\nRecord Not Found!\n");
}

// Update email
void update() {
    char name[50], email[50];
    int index, start;

    do {
        printf("\nEnter Name to Update : ");

        if (!readInput(name, sizeof(name)) ||
            !isValidName(name)) {
            printf("Invalid Name!\n");
            continue;
        }

        break;
    } while (1);

    index = hashFunction(name);
    start = index;

    while (table[index].status != 0) {
        if (table[index].status == 1 &&
            strcmp(table[index].name, name) == 0) {

            do {
                printf("Enter New Email : ");

                if (!readInput(email, sizeof(email)) ||
                    !isValidEmail(email)) {
                    printf("Invalid Email!\n");
                    continue;
                }
                break;
            } while (1);

            strcpy(table[index].email, email);

            printf("\nEmail Updated Successfully!\n");
            return;
        }
        index = (index + 1) % SIZE;
        if (index == start)
            break;
    }

    printf("\nRecord Not Found!\n");
}

// Delete record
void deleteRecord() {
    char name[50];
    int index, start;

    do {
        printf("\nEnter Name to Delete : ");

        if (!readInput(name, sizeof(name)) ||
            !isValidName(name)) {
            printf("Invalid Name!\n");
            continue;
        }

        break;
    } while (1);

    index = hashFunction(name);
    start = index;

    while (table[index].status != 0) {
        if (table[index].status == 1 &&
            strcmp(table[index].name, name) == 0) {

            table[index].status = 2;
            table[index].name[0] = '\0';
            table[index].email[0] = '\0';

            printf("\nRecord Deleted Successfully!\n");
            return;
        }
        index = (index + 1) % SIZE;
        if (index == start)
            break;
    }

    printf("\nRecord Not Found!\n");
}

// Display all records
void display() {
    int found = 0;
    printf("\n========== HASHMAP RECORDS ==========\n");
    for (int i = 0; i < SIZE; i++) {
        if (table[i].status == 1) {
            printf("\nIndex : %d\n", i);
            printf("Name  : %s\n", table[i].name);
            printf("Email : %s\n", table[i].email);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo Records Found!\n");
}

// Main function
int main() {
    char input[100];
    unsigned int choice;

    while (1) {
        printf("\n========== HASHMAP MENU ==========\n");
        printf("1. Insert Record\n");
        printf("2. Search Record\n");
        printf("3. Update Record\n");
        printf("4. Delete Record\n");
        printf("5. Display Records\n");
        printf("6. Exit\n");

        printf("Enter Choice : ");

        if (!readInput(input, sizeof(input))) {
            printf("Invalid Input!\n");
            continue;
        }

        if (!isNumber(input)) {
            printf("Invalid Choice! Enter Numbers Only.\n");
            continue;
        }

        choice = (unsigned int)atoi(input);

        switch (choice) {
            case 1:
                insert();
                break;

            case 2:
                search();
                break;

            case 3:
                update();
                break;

            case 4:
                deleteRecord();
                break;

            case 5:
                display();
                break;

            case 6:
                printf("\nExiting Program...\n");
                return 0;

            default:
                printf("\nInvalid Choice!\n");
        }
    }
}