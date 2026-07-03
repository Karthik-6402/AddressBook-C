#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>
//#include "populate.h"
int searchIndex[100];   
int searchCount = 0;

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    printf("Contact Details:\n");
    printf("%-15s %-15s %-15s\n","NAME","PHONE","EMAIL.ID");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-15s %-15s %-15s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    
    
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char str[100];
    int i=5;
    while(i>0)
    {
        printf("\nEnter the name\n");
        getchar();
        scanf("%[^\n]",str);

    
    if(validate_name(str)==1)
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name, str);
        //addressBook->contactCount++;
        break;
    }
    else
    {
        printf("Error -%d Attempts remaining\n",--i);
        if(validate_name(str)==2)
        {
            printf("Name should contain atleast 4 characters\n");
        }
        else if(validate_name(str)==3)
        {
            printf("Name should contain only alphabets\n");
        }
         else if(validate_name(str)==6)
        {
            printf("Name should contain digits only at end\n");
        }
        else
        {
            printf("Invalid contact\n");
        }
    }
    if(i==0)
    {
      printf("Invalid entry");
    }
   }
   i=5;
   while(i>0)
   {
    printf("Enter Mobile number\n");
    scanf("%s",str);
    if (validate_phone(addressBook,str)==1)
    {
        strcpy(addressBook->contacts[addressBook->contactCount].phone, str);
        //addressBook->contactCount++;
        break;

    }
    else
    {
         printf("Error -%d Attempts remaining\n",--i);
         if(validate_phone(addressBook,str)==0)
        {
            printf("Phone number must contain exactly 10 digits\n");
        }
        else if(validate_phone(addressBook,str)==2)
        {
            printf("First digit must be between 6 and 9\n");
        }
        else if(validate_phone(addressBook,str)==3)
        {
            printf("Symbols are not allowed in phone number\n");
        }
       else if(validate_phone(addressBook,str)==4)
        {
            printf("Phone number should be unique\n");
        }
        else{
            printf("Invalid contact\n");
        }
       
    }

   }
   i=5;
   while(i>0)
   {
    printf("Enter the Email.id\n");
    scanf("%s",str);

    if(validate_email(addressBook,str)==1)
    {
        strcpy(addressBook->contacts[addressBook->contactCount].email, str);
        addressBook->contactCount++;
        break;

    }
    else
    {
        printf("Error - %d Attempts remaining\n", --i);
    }

}
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
   int choice;
   char str[100];
   searchCount = 0;
   int selectedIndex = -1;
    printf("\nSearch Contact By:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    printf("Enter search value: ");
    scanf("%s",str);
    printf("\nS.No %-15s %-15s %-15s\n","NAME", "PHONE", "EMAIL");
          
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if ((choice == 1 && strcasestr( addressBook->contacts[i].name,str)!=NULL) ||
            (choice == 2 && strcmp(str, addressBook->contacts[i].phone) == 0) ||
            (choice == 3 && strcmp(str, addressBook->contacts[i].email) == 0))
        {
            searchIndex[searchCount] = i;

            printf("%-5d %-15s %-15s %-15s\n",searchCount + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            searchCount++;
        }
    }

    if (searchCount == 0)
    {
        printf("Contact not found\n");
        return;
    }

    if (searchCount > 1)
    {
        int serial;
        printf("\nMultiple contacts found.\n");
        printf("Enter serial number to select: ");
        scanf("%d", &serial);

        if (serial < 1 || serial > searchCount)
        {
            printf("Invalid serial number\n");
            searchCount = 0;
            return;
        }

        selectedIndex = searchIndex[serial - 1];
         printf("Selected Contact:\n");
    printf("%-15s %-15s %-15s\n", "NAME", "PHONE", "EMAIL");
    printf("%-15s %-15s %-15s\n",addressBook->contacts[selectedIndex].name,addressBook->contacts[selectedIndex].phone,addressBook->contacts[selectedIndex].email);
           
    }
    else
    {
        selectedIndex = searchIndex[0];
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
 int serial, index;
char temp[100];

searchContact(addressBook);

if (searchCount == 0)
{
    return;   // nothing to edit()
}

printf("press one to edit ");
scanf("%d", &serial);

if (serial < 1 || serial > searchCount)
{
    printf("Invalid serial number\n");
    return;
}

index = searchIndex[serial - 1];

printf("\nEditing Contact:\n");
printf("1. Name\n");
printf("2. Phone\n");
printf("3. Email\n");
printf("Enter choice: ");

int choice;
scanf("%d", &choice);

int attempts = 5;

switch (choice)
{
    case 1:
        while (attempts--)
        {
            printf("Enter new name: ");
            scanf("%s", temp);

            if (validate_name(temp) == 1)
            {
                strcpy(addressBook->contacts[index].name, temp);
                break;
            }
            printf("Invalid name. Attempts left: %d\n", attempts);
        }
        break;

    case 2:
        while (attempts--)
        {
            printf("Enter new phone: ");
            scanf("%s", temp);

            if (validate_phone(addressBook, temp) == 1)
            {
                strcpy(addressBook->contacts[index].phone, temp);
                break;
            }
            printf("Invalid phone. Attempts left: %d\n", attempts);
        }
        break;

    case 3:
        while (attempts--)
        {
            printf("Enter new email: ");
            scanf("%s", temp);

            if (validate_email(addressBook, temp) == 1)
            {
                strcpy(addressBook->contacts[index].email, temp);
                break;
            }
            printf("Invalid email. Attempts left: %d\n", attempts);
        }
        break;

    default:
        printf("Invalid choice\n");
        return;
}

printf("Contact updated successfully!\n");
}


void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
     searchContact(addressBook);

     if (searchCount == 0)
        return;

    int index = searchIndex[0];   

    char confirm[10];//for yes ,no,exist

    printf("\nDo you want to delete this contact? (YES / NO / Exit): ");
    scanf("%s", confirm);

for (int i = 0; confirm[i]; i++)
    confirm[i] = toupper(confirm[i]);

if (strcmp(confirm, "YES") == 0)
    {
      for (int i = index; i < addressBook->contactCount - 1; i++)
        addressBook->contacts[i] = addressBook->contacts[i + 1];
         addressBook->contactCount--;
        printf("Contact deleted successfully\n");
    }
else if (strcmp(confirm, "NO") == 0)
    {
        printf("Delete cancelled\n");
    }
   
}
int validate_name(char *str)
{
    int length=strlen(str);
    if (length < 4)
    {
        return 2;
    }

    for(int i=0; i<length-2; i++)
    {
        if(!(isalpha(str[i])||str[i]==' '))
        {
            return 3;
        }

    }
        //for(int i=0;i<length-1;i++)
    //{
        if(!(isalnum(str[length-1])))
        {
            return 6;
        }

    //}
    return 1;
}
int validate_phone(AddressBook *addressBook,char *str)
{
    int length = strlen(str);
    if(length!=10)
    {
        return 0;
    }
    else if(!(str[0]>='6' && str[0]<='9'))
    {
        return 2;
    }
    for(int i=0;str[i]!='\0';i++)
    {
        if(!(isdigit(str[i])))
        {
            return 3;
        }
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(str,addressBook->contacts[i].phone)==0)
        {
            return 4;
        }
    }
    return 1;
}
    int validate_email(AddressBook *addressBook,char *str)
{
        int atcount=0;
        int dotscount=0;
        int atposition=0;
        int dotsposition=0;
        int length=strlen(str);
        for(int i=0;i<length;i++)
        {
            /*
            if(!( isalnum(str[i])||str[i]=='@')||str[i]=='.')
            {
                printf("Invalid symbol in email\n");(using not symbol down other method )
                return 0;
            }
            */
            if((isalnum(str[i])) || str[i]=='@' || str[i]=='.')
            {
                continue;
            }
            return 0;
        }
        
        for(int i=0;i<length;i++)
        {
            //else if(str[i]=='@')
            if(str[i]=='@')
            {
                atcount++;
                atposition=i;

            }
            //else if(str[i]=='.')
            if(str[i]=='.')
            {
                dotscount++;
                dotsposition=i;

            }
        }
     if(atcount> 1 || atcount < 1)
    {
        printf("Email must contain one @ symbol\n");
        return 2;
    }
     if (dotscount==0)
    {
         printf("Email must contain dot (.)\n");
        return 3;
    }
      if(dotsposition < atposition)
    {
        printf("Dot must appear after @\n");
        return 4;
    }
     if(dotsposition==atposition + 1)
    {
        printf("Domain name missing\n");
        return 5;
    }
     for(int i = atposition + 1; i < dotsposition; i++)
   {
      if(!isalpha(str[i]))
    {
        printf("Only alphabets allowed between @ and .\n");
        return 6;
    }
     if(strcmp(&str[dotsposition], ".com") != 0)
    {
        printf("Email must end with .com\n");
        return 7;
    }

    }
        for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(str,addressBook->contacts[i].email)==0)
        {
            printf("Email ID already exists\n");
            return 8;
        }
    }

return 1;  
}
