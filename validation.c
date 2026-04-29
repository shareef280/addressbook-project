#include <stdio.h>
#include "contact.h"
#include<string.h>
#include <ctype.h>



Status name_valid(char*name){
    
    while(*name!='\0'){
        // checking name contain other than alphabets and space 
        if(!isalpha(*name)&& *name!=' '){
             return Failure;  
        }
        name++;
    }
    return Success;
}
Status number_valid(char *number){
    
    if(strlen(number)!=10){
        printf(RED"\nMobile number length must be 10.\n"RESET);
        return Failure;
    }
     // checking the number is start with  9,8,7,6 or not
    if( *number!='9' && *number!='8' && *number!='7' &&*number!='6'  ){
        printf(RED"\nMobile number must start with digits 6 to 9.\n"RESET);
        return Failure;
    }
    // checking all charcter are digits are not 
    while(*number!='\0'){
        if(!isdigit(*number)){
             printf(RED"\nMobile number must contain only digits.\n"RESET);
             return Failure;

            }
           number++;
    }

      return Success;
    
    
}
Status mail_valid(char *mail){
    char *temp=mail;
    int len=strlen(mail);
    int count=0;
    while(*mail!='\0'){
        if(isupper(*mail)){
           printf(RED"\nEmail should not contain uppercase letters.\n"RESET);
           return Failure;
        }
        if(isalnum(*mail)|| *mail=='@'|| *mail=='.'){
            at:
            if(*mail=='@'){// checking how many @ are present in mail id
              count++;
             mail++;
             if(*mail=='@')
               goto at;
              if(count>1){
                printf(RED"\nEmail should contain only one '@'.\n"RESET);
                return Failure;
              }
             // checking after @ should contain domain name that should be lower case alphabet
             if(!islower(*mail)){
                printf(RED"\n Invalid email domain. Use lowercase letters after '@'.\n"RESET);
                return Failure;
             }
             int flag=0;
              while (*mail!='\0')
              {   // checking whole domian name is lower case alphabet or not 
                  if(!islower(*mail)&& *mail!='.'){
                    printf(RED"\nInvalid email domain. use lowercase letters after '@'.\n"RESET);
                      return Failure;
                    }
                   
                mail++;
              }
               
              break;
            }
        }else{
            printf(RED"\nEmail must contain only letters, digits, '@' and '.'.\n"RESET);
          return Failure;
        }
          mail++;
    }
    if(len<7){
      printf(RED"\nEmail length must be at least 7 characters.\n"RESET);
      return Failure;
    }
    int res=strcmp(&temp[len-4],".com");// checking if .com is present or not in mail id 
    if(res==0)
      return Success;
    else{
        printf(RED"\nEmail must end with '.com'.\n"RESET);
      return Failure;
    }
}

void search_name(AddressBook *addressbook){
    step1:
    printf(CYAN"\n----- Searching contact by name -----\n"RESET);
    int res=search_by_name(addressbook);// searching name through name if found return value is index value of contact else -1
     if(res == -1){
    printf(RED "\nNo contact found.\n" RESET);
    }
    else if(res == -2){// if return value is -2 then the searching is canceled 
    printf(YELLOW "\nSearch cancelled.\n" RESET);
    }
      
    printf(YELLOW"\nDo you want to continue?\n"RESET);
    printf("1. Yes\n0. No\n");
    printf("Enter your choice: ");
   while(1){
     int a;
     if(scanf("%d",&a) != 1)
     {
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
    }
     if(a==1){
        goto step1;
     }
     else if(a==0)
     return;
     else
      printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
void search_mobile(AddressBook *addressbook){
    step1:
    printf(CYAN"\n----- Searching contact by mobile number -----\n"RESET);
    int res=search_by_number(addressbook);// serching contact through the number and return the index value of number if not found -1
     if(res==-1){
        printf(RED"\nNo contact found.\n"RESET);
     }
     printf(YELLOW"\nDo you want to continue?\n"RESET);
    printf("1. Yes\n0. No\n");
    printf("Enter your choice: ");
   while(1){
     int a;
     if(scanf("%d",&a) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
     if(a==1){
        goto step1;
     }
     else if(a==0)
     return;
     else
      printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
void search_mail(AddressBook *addressbook){
    step1:
   printf(CYAN"\n----- Searching contact by mail id -----\n"RESET);
    int res=search_by_mail(addressbook);// searching contact through mail id and return the index value of contact if not then -1
     if(res==-1){
        printf(RED"\nNo contact found.\n"RESET);
     }
     printf(YELLOW"\nDo you want to continue?\n"RESET);
    printf("1. Yes\n0. No\n");
    printf("Enter your choice: ");
   while(1){
     int a;
     if(scanf("%d",&a) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
     if(a==1){
        goto step1;
     }
     else if(a==0)
     return;
     else
      printf(RED "\nInvalid input. Try again...\n" RESET);
    }

}
void edit_name(AddressBook *addressbook)
{  step1:
    printf(CYAN"\n----- Editing contact by name -----\n"RESET);
    int res=search_by_name(addressbook);// serching contacts through name
    int index=res;
    if(res == -1){
    printf(RED "\nNo contact found.\n" RESET);
}
else if(res == -2){
    printf(YELLOW "\nSearch cancelled.\n" RESET);
}else
     {step2:
        printf("\nEnter a new name what do you want to add:");
        char newname[100];
        scanf(" %[^\n]",newname);
        int v=name_valid(newname);
        
        if(v ){
            strcpy(addressbook->contact_details[index].Name,newname);// storing new name while editing
            printf(GREEN"Contact updated successfully.\n"RESET);
        }
        else{
            if(!v)
            printf(RED"\nInvalid name. only alphabets and spaces are allowed.\n"RESET);
            goto step2;
        }
     }
   printf(YELLOW"\ndo you want to continue?\n"RESET);
      printf("1. Yes\n0. No\n");
      printf("Enter your choice: ");
   while(1){
     int a;
     if(scanf("%d",&a) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
     if(a==1){
        goto step1;
     }
     else if(a==0)
     return;
     else
      printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
void edit_mobile(AddressBook *addressbook)
{  step1:
    printf(CYAN"\n----- Editing contact by mobile number -----\n"RESET);
    int res=search_by_number(addressbook) ;// searching number to edit the number if found return value is index value of contact details
    int index=res;
     if(res == -1){
    printf(RED "\nNo contact found.\n" RESET);
    }
    else if(res == -2){
    printf(YELLOW "\nSearch cancelled.\n" RESET);
    }else
     {step2:
        printf("\nEnter A new mobile number what do you want to add:");
        char newnumber[100];
        scanf(" %[^\n]",newnumber);
        int v=number_valid(newnumber);
        int uniq=unique_number(addressbook,newnumber);
        if(v && uniq){
            strcpy(addressbook->contact_details[index].Mobile_number,newnumber);
            printf(GREEN"Contact updated successfully.\n"RESET);
        }
        else
        {
          // after geting error again go to the first line of code to again ask user to enter number
         goto step2;
        }
      }
     printf(YELLOW "\nDo you want to continue?\n" RESET);
      printf("1. Yes\n0. No\n");
      printf("Enter your choice: ");
   while(1){
     int a;
     if(scanf("%d",&a) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
     if(a==1){
        goto step1;
     }
     else if(a==0)
     return;
     else
      printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
void edit_mail(AddressBook *addressbook)
{ step1:
   printf(CYAN"\n-----Editing contact by mail -----\n"RESET);
     int res=search_by_mail(addressbook);// searching mail to edit the contact email id
     int index=res;
     if(res == -1){
    printf(RED "\nNo contact found.\n" RESET);
    }
     else if(res == -2){
     printf(YELLOW "\nSearch cancelled.\n" RESET);
     }else{step2:
        printf("\nEnter a mail id what do you want to add:");
        char newmail[100];
        scanf(" %[^\n]",newmail);
        int v=mail_valid(newmail);
        int uniq=unique_mail(addressbook,newmail);
        if(v && uniq){
            strcpy(addressbook->contact_details[index].Mail_ID,newmail);// storing new mail id while editing
            printf(GREEN"Contact updated successfully.\n"RESET);
        }
        else{
         // after geting error again ask user to enter mail id
         goto step2;
        }
     }    
    printf(YELLOW "\nDo you want to continue?\n" RESET);
      printf("1. Yes\n0. No\n");
      printf("Enter your choice: ");
   while(1){
     int a;
    if(scanf("%d",&a) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
     if(a==1){
        goto step1;
     }
     else if(a==0)
     return;
     else
      printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
void delete_name(AddressBook *addressbook)
{ step1:
    printf(CYAN"\n----Deleting contact by name -----\n"RESET);
     int res=search_by_name(addressbook);// searching conatct through name to delete the contact
     int i=res;
     if(res == -1){
    printf(RED "\nNo contact found.\n" RESET);
    }
    else if(res == -2){
    printf(YELLOW "\nSearch cancelled.\n" RESET);
    }else{
        step0:
        printf(YELLOW"\nAre you sure you want to delete this contact?\n"RESET);
        printf("1. Yes\n0. No\n");
        printf("Enter your choice: ");
        int option;
          if(scanf("%d",&option) != 1){
          printf(RED "\nInvalid input. Enter a number.\n" RESET);
          while(getchar() != '\n');  // clear buffer
          goto step0;
        }
         
        if(option){
             // deleteing contact by shifting the contact details of addressbook to the index value of contact 
            for( ;i<addressbook->contact_count-1;i++){
                  strcpy(addressbook->contact_details[i].Name,addressbook->contact_details[i+1].Name);
                  strcpy(addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i+1].Mobile_number);
                  strcpy(addressbook->contact_details[i].Mail_ID,addressbook->contact_details[i+1].Mail_ID);
            }
            addressbook->contact_count--;// reduce the value by 1 beacouse we deleting the 1 conatct 
            printf(GREEN"\nContact deleted successfully.\n"RESET);
        }
        else
        {  
          return;
        }
     }
     printf(YELLOW "\nDo you want to continue?\n" RESET);
      printf("1. Yes\n0.No\n");
      printf("Enter your choice: ");
   while(1)
   {
     int a;
     if(scanf("%d",&a) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
     if(a==1){
        goto step1;
     }
     else if(a==0)
     return;
     else
      printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
void delete_mobile(AddressBook *addressbook)
{ step1:
    printf(CYAN"\n----- Deleting contact by mobile number -----\n"RESET);
     int res=search_by_number(addressbook);// searching contact through mobile number to delete contact throgh the index value of contact
     int i;
     if(res == -1){
    printf(RED "\nNo contact found.\n" RESET);
     }
     else if(res == -2){
      printf(YELLOW "\nSearch cancelled.\n" RESET);
    }else{
        step0:
        printf(YELLOW"\nAre you sure you want to delete this contact?\n"RESET);
        printf("1. Yes\n0. No\n");
        printf("Enter your choice: ");
        int option;
          if(scanf("%d",&option) != 1){
          printf(RED "\nInvalid input. Enter a number.\n" RESET);
          while(getchar() != '\n');  // clear buffer
          goto step0;
        }
         
        if(option){// deleting conatct through shifting contact details to the index value of conatct
            for(i=res;i<addressbook->contact_count-1;i++){
                  strcpy(addressbook->contact_details[i].Name,addressbook->contact_details[i+1].Name);
                  strcpy(addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i+1].Mobile_number);
                  strcpy(addressbook->contact_details[i].Mail_ID,addressbook->contact_details[i+1].Mail_ID);
            }
            addressbook->contact_count--;// reducing the contact count by 1
           printf(GREEN"\nContact deleted successfully.\n"RESET);
        }
        else{
           
          return;
        }
     }
     printf(YELLOW"\nDo you want to continue?\n"RESET);
      printf("1. Yes\n0. No\n");
      printf("Enter your choice: ");
     while(1){
     int a;
     if(scanf("%d",&a) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
     if(a==1){
        goto step1;
     }
     else if(a==0)
     return;
     else
      printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
void delete_mail(AddressBook *addressbook)
{ step1:
    printf(CYAN"\n----- Deleting contact by mail -----\n"RESET);
     int res=search_by_mail(addressbook);// searching contact through mail id to delete conatact
     int i;
     if(res == -1){
    printf(RED "\nNo contact found.\n" RESET);
    }
    else if(res == -2){
    printf(YELLOW "\nSearch cancelled.\n" RESET);
    }else{
        step0:
        printf(YELLOW"\nAre you sure you want to delete this contact?\n"RESET);
        printf("1. Yes\n0. No\n");
        printf("Enter your choice: ");
        int option;
          if(scanf("%d",&option) != 1){
          printf(RED "\nInvalid input. Enter a number.\n" RESET);
          while(getchar() != '\n');  // clear buffer
          goto step0;
        }
         
        if(option){
            // deleting contact by shifting the details of contact details at the index value of contact
            for(i=res;i<addressbook->contact_count-1;i++){
                  strcpy(addressbook->contact_details[i].Name,addressbook->contact_details[i+1].Name);
                  strcpy(addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i+1].Mobile_number);
                  strcpy(addressbook->contact_details[i].Mail_ID,addressbook->contact_details[i+1].Mail_ID);
            }
            addressbook->contact_count--;// contact count reduced by 1
            printf(GREEN"\nContact deleted successfully.\n"RESET);
        }
        else{
           
          return;
        }
     } 
     printf(YELLOW"\nDo you want to continue?\n"RESET);
      printf("1. Yes\n0. No\n");
      printf("Enter your choice: ");
     while(1){
     int a;
     if(scanf("%d",&a) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
    }
     if(a==1){
        goto step1;
     }
     else if(a==0)
     return;
     else
      printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
Status unique_number(AddressBook *addressbook,char *number){
    for(int i=0;i<addressbook->contact_count;i++){
        // serching contact number is alredy present or not
        if(strcmp(addressbook->contact_details[i].Mobile_number,number)==0){
            printf(YELLOW"\nMobile number already exists. enter a different number.\n"RESET);
             return Failure;
        }
    }
    return Success;

}
Status unique_mail(AddressBook *addressbook,char *mail){
    for(int i=0;i<addressbook->contact_count;i++){
        // checking the mail id alredy present or not in structure
        if(strcmp(addressbook->contact_details[i].Mail_ID,mail)==0){
            printf(YELLOW"\nEmail already exists. enter a different email.\n"RESET);
          return Failure;
        }
    }
    return Success;

}
void edit_all(AddressBook *addressbook)
{  printf(CYAN"\n--------We are editing contact-----\n"RESET);
 while(1){
    step0:
   printf(CYAN"\n========== Searching contact for edit ==========\n"RESET);
   printf("1.By name\n2. By mobile number\n3. By email id\n4. Exit\n");
   printf("Enter your choice: ");
   int choice;
   if(scanf("%d",&choice) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
   int res;
   switch(choice)
   {  // to edit all fields of contact so searching the contact through name or mobile number or mail id
    case 1:
      res= search_by_name(addressbook);
      break;
      case 2:  
      res= search_by_number(addressbook);
      break;
      case 3: 
      res= search_by_mail(addressbook);
      break;
      case 4:
       printf(GREEN"\nSuccessfully exited from edit all!!!\n"RESET);
       return ;
      default:
       printf(RED "\nInvalid input. Try again...\n" RESET);
       goto step0;
   }if(res == -1){
    printf(RED "\nContact not found\n" RESET);
    continue;
}
else if(res == -2){
    printf(YELLOW "\nOperation cancelled\n" RESET);
    continue;
}
else{
    int index = res;
      step1:
        printf("\nENTER A NEW NAME WHAT DO YOU WANT TO ADD:");
        char newname[100];
        scanf(" %[^\n]",newname);
        int v=name_valid(newname);
         
        if(v){// storing new name in the conatct while editing
            strcpy(addressbook->contact_details[index].Name,newname);
            printf(GREEN"\nContact updated successfully.\n"RESET);
        }
        else{
          if(!v)
          printf(RED"\nInvalid name. only alphabets and spaces are allowed.\n"RESET);
            goto step1;
        }
        step2:
        printf("\nENTER A NEW MOBILE NUMBER WHAT DO YOU WANT TO ADD:");
        char newnumber[100];
        scanf(" %[^\n]",newnumber);
         v=number_valid(newnumber);
        int uniq=unique_number(addressbook,newnumber);
        if(v&& uniq){// storing the new mobile number while editing 
            strcpy(addressbook->contact_details[index].Mobile_number,newnumber);
           printf(GREEN"\nContact updated successfully.\n"RESET);
        }
        else{
           //after geting eror ask user to enter new number again
         goto step2;
        }
        step3:
        printf(CYAN"\nENTER A MAIL ID WHAT DO YOU WANT TO ADD:"RESET);
        char newmail[100];
        scanf(" %[^\n]",newmail);
         v=mail_valid(newmail);// checking the mail valid or not
        uniq=unique_mail(addressbook,newmail);// checking mail unique or not
        if(v&& uniq){// storing the new mail id while editing 
            strcpy(addressbook->contact_details[index].Mail_ID,newmail);
            printf(GREEN"\nContact updated successfully.\n"RESET);
        }
        else{
         //
         goto step3;
        }

     }
      
      printf(YELLOW"\nDo you want to continue?\n"RESET);
      printf("1. Yes\n0. No\n");
      printf("Enter your choice: ");
   while(1){
     int a;
    if(scanf("%d",&a) != 1){
    printf(RED "\nInvalid input. Enter a number.\n" RESET);
    while(getchar() != '\n');  // clear buffer
    continue;
}
     if(a==1){
        goto step0;
     }
     else if(a==0)
     return;
     else
       printf(RED "\nInvalid input. Try again...\n" RESET);
    }
}
}
Status search_by_name(AddressBook *addressbook)
{   step1:
    printf(CYAN"\nEnter name: "RESET);
    char name[100];
    scanf(" %[^\n]",name);
    int res=name_valid(name);// checking the name is valid or not 
    int flag=0;
    int arr[100];
    int count=0;
    char*ret;
    if(res){
        printf(CYAN"\n=============================================================\n"RESET);
        printf(CYAN"SL NO.    NAME            MOBILE NUMBER     EMAIL ID\n"RESET);
        printf(CYAN"=============================================================\n"RESET);
        for(int i=0;i<addressbook->contact_count;i++){
             // checking how many conatct saved through the duplicate name
            if((ret=strstr(addressbook->contact_details[i].Name,name))!=NULL)
            {
                

              printf(" %-6d   %-32s %-12s     %-36s\n",i + 1,addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
                flag++;
                arr[count++]=i;
            }
            
        }printf(CYAN"=============================================================\n"RESET);     
    }
    else
     {
        printf(RED"\nInvalid name. only alphabets and spaces are allowed.\n"RESET);
        goto step1;
     }
     if(flag>1){
        printf(YELLOW "\nMultiple contacts found for '%s'.\n" RESET, name);
        printf("Refine your search using:\n");
        printf("1. Mobile number\n");
        printf("2. Email ID\n");
        printf("3. Cancel\n");
        
        
       while(1)
     { printf("Enter your choice: ");
        int choice;
        if(scanf("%d",&choice) != 1){
        printf(RED "\nInvalid input. Enter a number.\n" RESET);
        while(getchar() != '\n');  // clear buffer
        continue;
        }
        switch(choice){
            case 1:
           return duplicate_name_number(addressbook,arr,count);// checking the exact contact after geting many duplicae names through mobile number
            
           case 2:
           return duplicate_name_mail(addressbook,arr,count);// checking the exact conatct after geting many dupliacte names throgh mail id 
            
           case 3:
           return -2;
           default:
           printf(RED "\nInvalid input. Try again...\n" RESET);
        }
     }
     }else if(flag==1){
        return arr[count-1];
     }
     else
        return -1;
}
Status search_by_number(AddressBook *addressbook)
{   step1:
    printf(CYAN"\nEnter mobile number: "RESET);
    char number[100];
    scanf(" %[^\n]",number);
    int res=number_valid(number);// checking number is valid or not
    if(res){
        for(int i=0;i<addressbook->contact_count;i++){
            int value=strcmp(addressbook->contact_details[i].Mobile_number,number);// checking the contact is present or not if present then print
            if(value==0)
            {
                printf(CYAN"\n==================================================================\n"RESET);
                printf(CYAN"SL NO.    NAME            MOBILE NUMBER     EMAIL ID\n"RESET);
                printf(CYAN"==================================================================\n"RESET);

              printf(" %-6d   %-32s %-12s     %-25s\n",i + 1,addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
              printf(CYAN"==================================================================\n"RESET);
                return i;
                
            }
        }     
    }
    else
     { // number is not valid then ask the user to enter valid number
        goto step1;
     } // if contact not found return -1 
        return -1;
}
Status search_by_mail(AddressBook *addressbook)
{   step1:
    printf(CYAN"\nEnter mail id: "RESET);
    char mail[100];
    scanf(" %[^\n]",mail);
    int res=mail_valid(mail);// checking the mail is valid or not 
    if(res){
        for(int i=0;i<addressbook->contact_count;i++){
            // searching contact through mail if present then print else return -1
            int value=strcmp(addressbook->contact_details[i].Mail_ID,mail);
            if(value==0)
            {  printf(CYAN"\n=============================================================\n"RESET);
                printf(CYAN"SL NO.    NAME            MOBILE NUMBER     EMAIL ID\n"RESET);
                printf(CYAN"=============================================================\n"RESET);

              printf(" %-6d   %-15s %-13s     %-20s\n",i + 1,addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
              printf(CYAN"=============================================================\n"RESET);
                return i;
                
            }
        }     
    }
    else
     { //after geting error message again ask the user to enter mail id 
        goto step1;
     }// if no contact found the return -1
        return -1;
}
Status duplicate_name_number(AddressBook*addressbook,int *arr,int count)
{   step1:
    printf(CYAN"\nEnter mobile number: "RESET);
    char number[100];
    scanf(" %[^\n]",number);
    int res=number_valid(number);// checking number is valid or not
    if(res){
        for(int i=0;i<count;i++){
            // serching conatct through number if present print the contact detail else return -1
            int value=strcmp(addressbook->contact_details[arr[i]].Mobile_number,number);
            if(value==0)
            {
                printf(CYAN"\n=============================================================\n"RESET);
                printf(CYAN"SL NO.    NAME            MOBILE NUMBER     EMAIL ID\n"RESET);
                printf(CYAN"=============================================================\n"RESET);

              printf(" %-6d   %-15s %-13s     %-20s\n",i + 1,addressbook->contact_details[arr[i]].Name,addressbook->contact_details[arr[i]].Mobile_number,addressbook->contact_details[arr[i]].Mail_ID);
              printf(CYAN"=============================================================\n"RESET);
                return arr[i];
                
            }
        }     
    }
    else
     {// if number is not valid then ask the user again to enter number
        goto step1;
     } // if contact not present then return -1
        return -1;


}
Status duplicate_name_mail(AddressBook* addressbook,int *arr,int count){
     step1:
    printf(CYAN"\nEnter mail id: "RESET);
    char mail[100];
    scanf(" %[^\n]",mail);
    int res=mail_valid(mail);// checking mail is valid or not
    if(res){
        for(int i=0;i<count;i++){
            // searching contact through mail if present then print else return -1
            int value=strcmp(addressbook->contact_details[arr[i]].Mail_ID,mail);
            if(value==0)
            {  printf(CYAN"\n=============================================================\n"RESET);
                printf(CYAN"SL NO.    NAME            MOBILE NUMBER     EMAIL ID\n"RESET);
                printf(CYAN"=============================================================\n"RESET);

              printf(" %-6d   %-15s %-13s     %-20s\n",i + 1,addressbook->contact_details[arr[i]].Name,addressbook->contact_details[arr[i]].Mobile_number,addressbook->contact_details[arr[i]].Mail_ID);
              printf(CYAN"=============================================================\n"RESET);
                return arr[i];
                
            }
        }     
    }
    else
     {  // if mail id is not valid then again ask the user to enter mail id 
        goto step1;
     }  // if contact not found then return -1
        return -1;

}
