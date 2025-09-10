#include "addressbook.h"
int main()
{
    int count = 0;
    int choice;
   
    Contact *contacts;
    contacts=(Contact*)malloc(sizeof(Contact)*maxcontacts);

   while(1)
   {
      printf("\n------- ADDRESS BOOK MENU -------\n");
      printf("1.ADD CONTACTS\n2.DISPLAY CONTACTS\n3. SEARCH CONTACT\n4. EDIT CONTACT\n5. DELETE CONTACT\n6.WRITE INTO FILE\n7. EXIT\n");
        printf("Enter the choice:\n");
        scanf("%d",&choice);
    
     switch (choice) {
        case 1:addcontact(contacts,&count);  
        break;
            
        case 2: displaycontacts(contacts, count); 
            break;
        case 3: searchcontact(contacts, count); 
                break;
        case 4: editcontact(contacts, count); 
                break;
        case 5: deletecontact(contacts, &count); 
               break;
        case 6:intofile(contacts,count);
                break;

        case 7: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }

   }

}