/*
major project : 01
name: shareef sab
date : 6/4/2026
description: The Address Book Management System is a C-based application used to store and manage contact details such as name, phone number, and email. 
            It allows users to add, view, search, edit, and delete contacts efficiently. The project uses structures and file handling to store data permanently and 
            ensures basic input validation for accuracy. 
*/


#include <stdio.h>
#include "contact.h"
/* Structure declaration */

int main()
{
    /* Variable and structre defintion */
     
    AddressBook addressbook;
    addressbook.contact_count = 0;
    load_file(&addressbook);
    printf(CYAN "\n========== ADDRESS BOOK ==========\n\n" RESET);
    while (1)
    {  
        printf(CYAN "\n========== Address book menu ==========\n" RESET);
        printf("1. Add contact\n2. Search contact\n3. Edit contact\n4. Delete contact\n5. Display contacts\n6. Save contacts\n7. Exit\n");
        printf("--------------------------------------\n");
        printf(CYAN "Enter your choice: " RESET);
        int option;
        if(scanf("%d",&option) != 1){
        printf(RED "\nInvalid input. Enter a number.\n" RESET);
        while(getchar() != '\n');  // clear buffer
        continue;
        }

        switch (option) /* Based on choosed option */
        {
        case 1:
        {
            create_contact(&addressbook);
            break;
        }

        case 2:
        {  // search contacts function call
            search_contacts(&addressbook);
            break;
        }
        case 3:
             // edit contacts function call
            edit_contact(&addressbook);
            break;

        case 4:
        {
             //delete contacts function call
            delete_contact(&addressbook);
            break;
        }
        case 5:
        {
            printf(CYAN"\n========== Contact list ==========\n"RESET);
            list_contacts(&addressbook);
            break;
        }

        case 6:
            printf(YELLOW"\nSaving contacts\n"RESET);
            save_contacts(&addressbook);
            break;

        case 7:
           printf(YELLOW "\nSaving and exiting...\n" RESET);
            save_contacts(&addressbook);
            return 0;

        default:
            printf(RED "\nInvalid Option \n" RESET);
            break;
        }
    }
    return 0;
}
