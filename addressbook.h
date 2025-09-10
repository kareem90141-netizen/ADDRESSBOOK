#pragma once
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
# define maxcontacts 100

typedef struct
{
    char name[50];
    char phone[11];
    char email[50];

}Contact;
void namecheck(Contact *contacts,int count,int index);
void numbercheck(Contact *contacts,int count,int index);
void emailcheck(Contact *contacts,int count,int index);
void addcontact(Contact *contacts,int *count);
void displaycontacts(Contact *contacts,int count);
void searchcontact(Contact *contacts,int count);
void editcontact(Contact *contacts,int count);
void deletecontact(Contact *contacts,int *count); 
void intofile(Contact *contacts,int count);  
