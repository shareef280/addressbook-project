#ifndef CONTACT_H
#define CONTACT_H
 

// 🔴 COLORS
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define CYAN    "\033[1;36m"
#define RESET   "\033[0m"
// Structures for the Fields
typedef struct Contact_data
{
    char Name[32];
    char Mobile_number[11];
    char Mail_ID[35];

} Contacts;

// Structures foe the Contact deatils
typedef struct AddressBook_Data
{
    // Array of structures for the Fields sturucture
    Contacts contact_details[100];
    // To keep the track no of contact count
    int contact_count;
} AddressBook;
// enumerator for the program if success or not
typedef enum Status_info
{
    Failure,// 0
    Success,// 1
} Status;

/* Function declarations */

Status create_contact(AddressBook *);
void list_contacts(AddressBook *);
Status search_contacts(AddressBook *);
Status edit_contact(AddressBook *);
Status delete_contact(AddressBook *);
Status save_contacts(AddressBook *);
Status name_valid(char*name);
Status number_valid(char *number);
Status mail_valid(char *mail);
void search_name(AddressBook *addressbook);
void search_mobile(AddressBook *addressbook);
void search_mail(AddressBook *addressbook);
void edit_name(AddressBook *addressbook);
void edit_mobile(AddressBook *addressbook);
void edit_mail(AddressBook *addressbook);
void delete_name(AddressBook *addressbook);
void delete_mobile(AddressBook *addressbook);
void delete_mail(AddressBook *addressbook);
Status unique_number(AddressBook *addressbook,char *number);
Status unique_mail(AddressBook *addressbook,char *mail);
void edit_all(AddressBook *addressbook);
Status search_by_name(AddressBook *addressbook);
Status search_by_number(AddressBook *addressbook);
Status search_by_mail(AddressBook *addressbook);
Status duplicate_name_number(AddressBook*addressbook,int *arr,int count);
Status duplicate_name_mail(AddressBook* addressbook,int *arr,int count);
void load_file(AddressBook*addressbook);

#endif
// CONTACT_H
// CONTACT_H