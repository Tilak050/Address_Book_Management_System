#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>
#include<string.h>

struct Contact
{
        char Name[50];
        char Phone[50];
        char Email[50];
};

struct AddressBook
{
        struct Contact contact[100];
        int contactCount;
        int index_record[100];
        int ir_size;
};


void pull_file_data(struct AddressBook *, char *);//1
void push_data_to_file(struct AddressBook *, char *);//11
void add_contact(struct AddressBook *address);//2
int search_contact(struct AddressBook *address,int flag);//6
void edit_contact(struct AddressBook *address);//12
void delete_contact(struct AddressBook *address);//10
void list_contacts(struct AddressBook *address);//5
int mobile_verify(char mobile[]);//3
int gmail_verify(char gmail[]);//4
int name_verify(char name[]);
int search_by_name(struct AddressBook *, char name[], int flag);//7
int search_by_phone(struct AddressBook *, char phone[],int flag);//8
int search_by_gmail(struct AddressBook *, char gmail[],int flag);//9

#endif