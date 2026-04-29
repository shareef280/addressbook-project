#include <stdio.h>
#include "contact.h"
#include<string.h>
#include <ctype.h>


// Function Definitions
Status create_contact(AddressBook *addressbook)
{   printf(CYAN "\n-------------Creating contact---------------\n" RESET);
   step1:
     printf(CYAN"\nEnter name: "RESET);
    char name[100];
    scanf(" %[^\n]",name);
    int res=name_valid(name);// return value is 1 if name valid else zero
    
    if(res ){
      strcpy(addressbook->contact_details[addressbook->contact_count].Name,name);//storing the name into contact 
       printf(GREEN"\nName saved successfully.\n\n"RESET);
    }
     else{
      if(!res)
        printf(RED"\n Invalid name. only alphabets and spaces are allowed.\n"RESET);
      
       goto step1;
    }
    step2:
     printf(CYAN"\nEnter mobile number:"RESET);
    char number[100];
    scanf(" %[^\n]",number);
   res=number_valid(number);// phone number is if valid return value is 1 other than 0
   int uniq=unique_number(addressbook,number);// if number is unique then return value 1 other than 0
   
    if(res && uniq){
      strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number,number);// storing mobile number into contatcs
      printf(GREEN"\nMobile number saved successfully.\n\n"RESET);
    }
    else{
        goto step2;
    }
    step3:
     printf(CYAN"\nEnter mail id:"RESET);
    char mail[100];
    scanf(" %[^\n]",mail);
    res=mail_valid(mail);// mail if valid return value 1 if not valid then 0
     uniq=unique_mail(addressbook,mail);// checking mail is uniq or not
  
    if(res && uniq){
      strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID,mail);
      printf(GREEN"\nEmail id saved successfully.\n\n"RESET);
    }
   
    else{
       
     goto step3;
    }
    addressbook->contact_count++;
    printf(GREEN"\n Contacts saved successfully.\n"RESET);
    printf(YELLOW"\nDo you want to continue?\n"RESET);
    printf("1. Yes\n0. No\n");
    printf("Enter your choice: ");
    while(1){
    int choice;
    if(scanf("%d",&choice) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
    }
    if(choice==1){
      goto step1;
    }else if(choice==0)
       return Success;
      else
       printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
// dispalying all the contact details on screen
void list_contacts(AddressBook *addressbook)
{ 
    printf("\nTotal Number of Contacts: %d\n", addressbook->contact_count);
  if(addressbook->contact_count==0)
  {
     printf(RED"\nNo contacts available. please add a contact first.\n"RESET);
  }else{
 
  printf(CYAN"\n=============================================================\n"RESET);
  printf(CYAN"SL NO.    NAME            MOBILE NUMBER     EMAIL ID\n"RESET);
  printf(CYAN"=============================================================\n"RESET);

 for(int i = 0; i < addressbook->contact_count; i++)
 {
    printf(" %-4d   %-32s %-12s     %-36s\n",i + 1,addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
  }

  printf(CYAN"=============================================================\n"RESET);
}
   printf("\nPress enter to continue...");
    getchar();// to read previous \n in standard input
    getchar();  
}

Status search_contacts(AddressBook *addressbook)
{
  while(1){
   printf(CYAN"\n========== Search contact ==========\n"RESET);
   printf("1. By name\n2. By mobile number\n3. By email id\n4. Exit\n");
   printf("Enter your choice: "); 
    int option; 
    if(scanf("%d",&option) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
    
      switch(option){
        case 1:
        search_name(addressbook);// search contact throgh name of contact
        break;
        case 2:
        search_mobile(addressbook);// search contact through phone number
        break;
        case 3:
        search_mail(addressbook);// search conatct through mail id
        break;
        case 4:
            return 0;
        default:
        printf(RED"Invalid input\n"RESET);

       }
    
      }
    return Success;
}
Status edit_contact(AddressBook *addressbook)
{ 
  while(1){
 printf(CYAN"\n========== Edit contact ==========\n"RESET);
 printf("1. Name\n2. Mobile number\n3. Email id\n4.Edit all\n5.Exit\n");
 printf("Enter your choice: ");
    
     int option;  
    if(scanf("%d",&option) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
      switch(option){
        case 1:
        edit_name(addressbook);// editing  contact  name 
        break;
        case 2:
        edit_mobile(addressbook);// editing contacts mobile number
        break;
        case 3:
        edit_mail(addressbook);// editing contacts mail id
        break;
        case 4:
        edit_all(addressbook);// editing all features of contact
        break;
        case 5:
            return 0;
        default:
        printf(RED"Invalid input\n"RESET);
        

       }
      }
    
    return Success;
}

Status delete_contact(AddressBook *addressbook)
{
  while(1){
 printf(CYAN"\n========== Delete contact ==========\n"RESET);
 printf("1. Name\n2.Mobile number\n3. Email id\n4. Exit\n");
 printf("Enter your choice: ");
    
    int option;  
    if(scanf("%d",&option) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
    
      switch(option){
        case 1:
        delete_name(addressbook);// delete contact through name 
        break;
        case 2:
        delete_mobile(addressbook);// delete contact through mobile number
        break;
        case 3:
        delete_mail(addressbook);// delete conatct through mail id
        break;
        case 4:
            return 0;
        default:
        printf(RED"Invalid input\n"RESET);
       }
  }
    return Success;
}
Status save_contacts(AddressBook *addressbook)
{  FILE*fp=fopen("addressbook.txt","w");// opening file in write mode
  if(addressbook->contact_count==0){
    printf("no contacts are available in structure\n");
    return Failure;
  }
   fprintf(fp,"#%d\n",addressbook->contact_count);// printing the number of contacts in addressbook into file 
   int i=0;
   while(i<addressbook->contact_count){
    fprintf(fp,"%s,%s,%s\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
    i++;
   }
   fclose(fp);// closing file what we open previous

    return Success;
}
void load_file(AddressBook*addressbook){
    FILE*fp=fopen("addressbook.txt","r");// opening file in read mode to load the data into structure
    if(fp==NULL){
      printf("File not created\n");
      return;
    }
    fscanf(fp,"#%d\n",&addressbook->contact_count);// load no of contacts into contcat count
    int i=0;
    while(i<addressbook->contact_count){
        fscanf(fp," %[^,],%[^,],%[^\n]\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
        i++;
    }
    fclose(fp);// closing file after loading

}

 