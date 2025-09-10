#include "addressbook.h"
void namecheck(Contact *contacts,int count,int index)
{
    while(1)
    {
        printf("Enter the name:\n");
        scanf(" %[^\n]",contacts[index].name);
        while(getchar() != '\n');
        int valid=1;
        for(int i=0;contacts[index].name[i]!='\0';i++)
        {
            if(!isalpha(contacts[index].name[i]))
            {
                printf("THE NAME SHOULD CONTAIN ONLY ALPHABETS\n");
                valid=0;
                break;
            }
        }
        if(valid)
        break;
    }
}
void numbercheck(Contact *contacts,int count,int index)
{
   
    while(1)
    {
        printf("Enter the number:\n");
        scanf(" %[^\n]",contacts[index].phone);
        while(getchar() != '\n');
        int valid=1;
        for(int k=0;contacts[index].phone[k]!='\0';k++)
        {
            if(!isdigit(contacts[index].phone[k]))
            {
                printf("THE NUMBER SHOULD CONTAIN ONLY DIGITS\n");
                valid=0;
                break;
            }

        }
        if(!valid)
            continue;
        int len=strlen(contacts[index].phone);
        if(len>10)
        {
            printf("YOU ENTERED EXTRA DIGITS:\n");
            for(int j=10;j<len;j++)
            printf("%c ",contacts[index].phone[j]);
            printf("ENTER 10 DIGITS ONLY:\n");
            continue;
        }
        else if(len<10)
        {
            printf("U ENTERD LESSTHAN 10 DIGITS\n");
            continue;
        } 
        int duplicate=0;
        for(int d=0;d<count;d++)
        {
            if(d!=index && strcmp(contacts[d].phone,contacts[index].phone)==0)
            {
                printf("CONTACT ALREADY EXISTS\n");
                duplicate=1;
                break;
            }
        }
        if(duplicate)
        continue;
        break;

    }
}
void emailcheck(Contact *contacts,int count,int index)
{
    
    while(1)
    {
        printf("ENTER THE EMAIL ADRESS:\n");
        scanf(" %[^\n]",contacts[index].email);
        while(getchar() != '\n');
        int valid=1;
        for(int j=0;contacts[index].email[j]!='\0';j++)
        {
            char c=contacts[index].email[j];
            if(!(c >= 'a' && c <='z')&&
                !(c >= '0' && c<='9')&&
                   c != '@' && c!= '.')
            {
                    
                printf("EMAIL SHOULD ONLY CONTAIN LOWERCASES AND DIGITS(except @ and .)\n");
                valid=0;
                break;
            }
                
        }
        if(!valid)
        {
            continue;
        }

        int atcount=0;
        int dotcount=0;
        const char *atpos=NULL;
        for(int k=0;contacts[index].email[k]!='\0';k++)
        {
            if(contacts[index].email[k] == '@')
            {
                atcount++;
                atpos = &contacts[index].email[k];
            }
            if(contacts[index].email[k] == '.')
            dotcount++;
        }
        if(atcount != 1 || dotcount !=1)
        {
            printf("INVALID EMAIL:\n");
            continue; 
        }
        if(!(atpos != NULL  && strcmp(atpos+1,"gmail.com")==0))
        {
            printf("INVALID\n");
            continue;

        }
            
        int duplicate=0;
        for(int d=0;d<count;d++)
        {
            if(d != index && strcmp(contacts[d].email,contacts[index].email)==0)
            {
                printf("SORRY!....EMAIL ADDRESS ALREADY EXISTS\n");
                duplicate=1;
                break;
            }
        }
        if(duplicate)
        continue;
        printf("VALID\n");
        break;
    }
}
void addcontact(Contact *contacts,int *count)  
{

    if(*count >= maxcontacts)
    {
        printf("Contact list is full\n");
        return;
    }
    int index=*count;
    namecheck(contacts,*count,index);
    numbercheck(contacts,*count,index);
    emailcheck(contacts,*count,index);           
    (*count)++;
    printf("#%d Contact saved successfully\n",*count);
           
}

void displaycontacts(Contact *contacts,int count)
{
    if(count==0)
    {
    printf("No contacts found\n");
    return;
    }
    for(int i=0;i<count;i++)
    {
        printf("Contact#%d\n",i+1);
        printf("Name :%s\n",contacts[i].name);
        printf("Phone:%s\n",contacts[i].phone);
        printf("Email :%s\n",contacts[i].email);

    }
}
void searchcontact(Contact *contacts,int count)
{
    if(count==0)
    {
        printf("NO CONTACTS FOUND!\n");
        return;
    }
    int choice;
    char nen[50];     //nen  is name,email,number
    printf("Search by:\n1.Name\n2.Number\n3.Email\n");
    printf("ENTER YOUR CHOICE:\n");
    scanf("%d",&choice);
    printf("Enter Name (or) Number (or) Email:\n");
    scanf(" %[^\n]",nen);
    while(getchar() != '\n');

    int indices[100];
    int matchcount=0;
    for(int i=0;i<count;i++)
    {
        int match=0;
        switch(choice)
        {
            case 1:  //by name
                if(strcmp(contacts[i].name,nen)==0)
                match=1;
                break;
            case 2:  //by number
                if(strcmp(contacts[i].phone,nen)==0)
                match=1;
                break;
            case 3:  //by email
                if(strcmp(contacts[i].email,nen)==0)
                match=1;
                break;
        }
        if(match)
          indices[matchcount++]=i;
    }
    if(matchcount==0)
    {
        printf("NO CONTACT IS FOUND\n");
        return;
    }
    else
    {
        for(int i=0;i<matchcount;i++)
        {
            printf("Name is:%s\n",contacts[indices[i]].name);
            printf("Phone is:%s\n",contacts[indices[i]].phone);
            printf("Email is:%s\n",contacts[indices[i]].email);
        }

    }
 
}

void editcontact(Contact *contacts,int count)
{
    if(count==0)
    {
        printf("NO CONTACTS FOUND!\n");
        return;
    }
    int choice;
    char nen[50];
    printf("Edit by:\n1.Name\n2.Number\n3.Email\n");
    printf("ENTER YOUR CHOICE:\n");
    scanf("%d", &choice);
    
    printf("Enter Name (or) Number (or) Email:\n");
    scanf(" %[^\n]", nen);
    while(getchar() != '\n');

  
    for(int i=0;i<count;i++)
    {
        int found=0;
        
        switch(choice)
        {
            case 1:  //by name
                if(strcmp(contacts[i].name,nen)==0)
                found=1;
                break;
            case 2:  //by number
                if(strcmp(contacts[i].phone,nen)==0)
                found=1;
                break;
            case 3:  //by email
                if(strcmp(contacts[i].email,nen)==0)
                found=1;
                break;
        }
    
        if(found)
        {
            printf("EDITING THE BELOW CONTACT:\n");
            printf("CURRENT NAME:%s\n",contacts[i].name);
            printf("CURRENT PHONE:%s\n",contacts[i].phone);
            printf("CURRENT EMAIL:%s\n",contacts[i].email);

          
            // printf("ENTER NEW NAME:\n");
            //scanf(" %[^\n]",contacts[i].name);
            namecheck(contacts,count,i);
               
            
            //printf("ENTER NEW NUMBER:\n");
           // scanf(" %[^\n]",contacts[i].phone);
            numbercheck(contacts,count,i);

               
           // printf("ENTER NEW EMAIL:\n");
            //scanf(" %[^\n]",contacts[i].email);
            emailcheck(contacts,count,i);
            printf("CONTACT IS EDITED\n");
            return;
        } 
    }
         printf("CONTACT NOT FOUND!...\n");
       
}
    
void deletecontact(Contact *contacts, int *count)   // Here we have to decrease value by 1 if deleted so we use pointer to access that count
{
    int choice;
    printf("Choose:\n1.Name\n2.Number\n3.Email\n");
    scanf("%d",&choice);

    char delete[30];
    printf("Enter Name (or) Number (or) Email:\n");
    scanf(" %[^\n]", delete);  // safer for spaces too
    while(getchar() != '\n');
     
    int indices[100];
    int matchcount=0;

    for (int i = 0; i < *count; i++)
    {
        int match = 0;
        switch (choice)
        {
            case 1:  // by name
                if (strcmp(contacts[i].name, delete) == 0)
                    match = 1;
                break;
            case 2:  // by number
                if (strcmp(contacts[i].phone, delete) == 0)
                    match = 1;
                break;
            case 3:  // by email
                if (strcmp(contacts[i].email, delete) == 0)
                    match = 1;
                break;
            default:
                printf("Invalid option\n");
                return;
        }
        if(match)
           indices[matchcount++]=i;   //storing the indices having same name
    }
    if(matchcount==0)
    {
        printf("NO CONTACTS FOUND!...\n");
        return;
    }
    else if(matchcount==1)
    {
        // Shift remaining contacts
            for (int j = indices[0]; j < (*count) - 1; j++)
            {
                contacts[j] = contacts[j + 1];
            }
            (*count)--;
            printf("CONTACT DELETED SUCCESSFULLY\n");
            return;
    }
    else
    {
        printf("MULTIPLE CONTACTS FOUND.PLEASE SPECIFY NUMBER\n");
        for(int i=0;i<matchcount;i++)
        {
            printf("Name : %s , Number : %s, Email : %s\n",contacts[indices[i]].name,contacts[indices[i]].phone,contacts[indices[i]].email);
        }
        int select;
        printf("SELECT CONTACT NUMBER\n");
        scanf("%d", &select);
        while(getchar() != '\n');
        if(select<1 || select>matchcount)
        {
            printf("INVALID SELECTION\n");
            return;
        }
        int idx=indices[select-1];
        for(int j=idx;j<(*count)-1;j++)
        {
            contacts[j]=contacts[j+1];
        }
        (*count)--;
        printf("CONTACT DELETED SUCCESSFULLY\n");
        return;
    }


}
void intofile(Contact *contacts,int count)
{
    FILE *fp=fopen("Adressbook.txt","w");
    if(fp==NULL)
    {
        printf("Error!...\n");
        return;
    }
    for(int i=0;i<count;i++)
    {
        fprintf(fp,"Contact#%d",i+1);
        fprintf(fp,"Name : %s\n",contacts[i].name);
        fprintf(fp,"Phone : %s\n",contacts[i].phone);
        fprintf(fp,"Email : %s\n",contacts[i].email);
        fprintf(fp,"----------------------\n");
    }
    fclose(fp);
    printf("All contacts are saved to Addressbook.txt successfully\n");

}