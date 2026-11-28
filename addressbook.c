#include "addressbook.h"
void pull_file_data(struct AddressBook *address,char *f_name)
{
    FILE *fptr = fopen(f_name,"r");
    if(fptr==NULL)
    {
        printf("File not found\n");
        return;
    }
    int i=0;
    char name[50],mob[50],gmail[50];
    int ret = fscanf(fptr,"%49[^,],%49[^,],%49[^\n]\n",name,mob,gmail);
    while(ret==3 && i<100)
    {
        strcpy(address->contact[i].Name,name);
        strcpy(address->contact[i].Phone,mob);
        strcpy(address->contact[i].Email,gmail);
        address->contactCount++;
        i++;
        ret = fscanf(fptr,"%49[^,],%49[^,],%49[^\n]\n",name,mob,gmail);
    }
    fclose(fptr);   
}

void add_contact(struct AddressBook *address)
{
    if(address->contactCount >= 100)
    {
        printf("Address Book is full\n");
        return;
    }
    char mob[11],gmail[30],name[30];
    printf("Enter the name: ");
    scanf(" %29[^\n]",name);
    int ret = name_verify(name);
    while(ret)
    {
        printf("Enter the name: ");
        scanf(" %29[^\n]",name);
        ret = name_verify(name);        
    }
    strcpy(address->contact[address->contactCount].Name,name);
    printf("Enter the mobile no: ");
    scanf(" %10[^\n]",mob);
    ret=mobile_verify(mob);
    while(ret)
    {
        printf("Invalid please try again\n");
        printf("Enter the mobile no: ");
        scanf(" %10[^\n]",mob);
        ret = mobile_verify(mob);
    }
    strcpy(address->contact[address->contactCount].Phone,mob);    
    
    printf("Enter the email: ");
    scanf(" %29[^\n]",gmail);
    ret = gmail_verify(gmail);;
    while(ret)
    {
        printf("Invalid email try again\n");
        printf("Enter the email: ");
        scanf(" %29[^\n]",gmail);
        ret = gmail_verify(gmail);        
    }
    strcpy(address->contact[address->contactCount].Email,gmail);
    address->contactCount++;
    printf("Contact Added Successfully\n");
}

int mobile_verify(char mobile[])
{
    
    if(mobile[0]>='6' && mobile[0]<='9')
    {
        int mobCount = strlen(mobile);
        if(mobCount == 10)
        {
            for(int i=0;i<10;i++)
            {
                if(mobile[i] < '0'||mobile[i] > '9')
                    return 1;
            }
            return 0;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}

int gmail_verify(char gmail[])
{
    int at_count = 0;
    int dot_count = 0;
    int at_index = -1;
    int dot_index = -1;
    size_t length = strlen(gmail);

    for (size_t i = 0; i < length; i++)
    {
        if (gmail[i] == '@')
        {
            at_count++;
            at_index = (int)i;
        }
        else if (gmail[i] == '.')
        {
            dot_count++;
            dot_index = (int)i;
        }
        else if (!((gmail[i] >= 'A' && gmail[i] <= 'Z') ||
                   (gmail[i] >= 'a' && gmail[i] <= 'z') ||
                   (gmail[i] >= '0' && gmail[i] <= '9')))
        {
            return 1;
        }
    }

    if (at_count != 1 || dot_count != 1 || at_index <= 0 ||
        dot_index <= at_index + 1 || dot_index != (int)length - 4)
    {
        return 1;
    }

    if (strcmp(&gmail[dot_index], ".com") != 0)
    {
        return 1;
    }

    return 0;
}

int name_verify(char name[])
{
    if(name[0]<'A' || name[0]>'Z')
    {
        printf("The first letter must be a capital letter!\n");
        return 1;
    }
    for(int i=0;name[i]!='\0';i++)
    {
        if(name[i]>='0' && name[i]<='9')
        {
            printf("Name cannot contain number\n");
            return 1;
        }
    }
    return 0;
}

int search_contact(struct AddressBook *address,int flag)
{
    int choice,ret=1;
    while(ret)
    {
        printf("1.Search by name\n");
        printf("2.Search by mobile\n");
        printf("3.Search by email\n"); 
        printf("Enter your choice: ");   
        scanf(" %d",&choice);
        switch(choice)
        {
            case 1:
            {
                char name[30];
                printf("Enter the name: ");
                scanf(" %29[^\n]",name);
                ret = name_verify(name);
                while(ret)
                {
                    printf("Enter the name: ");
                    scanf(" %29[^\n]",name);
                    ret = name_verify(name);        
                }
                if(flag==0)
                {
                    int cr = search_by_name(address,name,0);
                    return cr;
                } else if(flag==1){
                    int cr = search_by_name(address,name,1);
                    return cr;
                }
                break;
            }
            case 2:
            {
                char mob[11];
                printf("Enter the mobile no: ");
                scanf(" %10[^\n]",mob);
                int ret=mobile_verify(mob);
                while(ret)
                {
                    printf("Invalid please try again\n");
                    printf("Enter the mobile no: ");
                    scanf(" %10[^\n]",mob);
                    ret = mobile_verify(mob);
                }
                if(flag==0)
                {
                    int cr = search_by_phone(address,mob,0);
                    return cr;
                } else if(flag==1){
                    int cr = search_by_phone(address,mob,1);
                    return cr;
                }
                break;
            }
            case 3:
            {
                char gmail[30];
                printf("Enter the email no: ");
                scanf(" %29[^\n]",gmail);
                int ret = gmail_verify(gmail);
                while(ret)
                {
                    printf("Invalid email try again\n");
                    printf("Enter the email: ");
                    scanf(" %29[^\n]",gmail);
                    ret = gmail_verify(gmail);        
                }
                if(flag==0)
                {
                    int cr = search_by_gmail(address,gmail,0);
                    return cr;
                } else if(flag==1){
                    int cr = search_by_gmail(address,gmail,1);
                    return cr;
                }
                break;
            }
            default:
                printf("Invalid choice");
        }       

    }
    return 1;
}

int search_by_name(struct AddressBook *address, char name[],int flag)
{
    int n=1,found=0;
    for(int i=0;i<address->contactCount;i++)
    {
        if(strcmp(address->contact[i].Name,name)==0)
        {
            printf("%d.%s,%s,%s\n",n++,address->contact[i].Name,address->contact[i].Phone,address->contact[i].Email);  
            if(flag==1)
            {
                address->index_record[i] = 1;
            }
            found = 1; 
        }     
    }
    if(found == 0)
    {
        printf("Contact Not Found\n\n");
        return 1;
    } else {
        printf("\n");
        return 0; 
    } 
}

int search_by_phone(struct AddressBook *address, char mobile[],int flag)
{
    int n=1,found=0;
    for(int i=0;i<address->contactCount;i++)
    {
        if(strcmp(address->contact[i].Phone,mobile)==0)
        {
            printf("%d.%s,%s,%s\n",n++,address->contact[i].Name,address->contact[i].Phone,address->contact[i].Email);  
            if(flag==1)
            {
                address->index_record[i] = 1;
            }
            found = 1; 
        }     
    }
    if(found == 0)
    {
        printf("Contact Not Found\n\n");
        return 1;
    } else {
        printf("\n");
        return 0;
    }
     
}

int search_by_gmail(struct AddressBook *address, char gmail[],int flag)
{
    int n=1,found=0;
    for(int i=0;i<address->contactCount;i++)
    {
        if(strcmp(address->contact[i].Email,gmail)==0)
        {
            printf("%d.%s,%s,%s\n",n++,address->contact[i].Name,address->contact[i].Phone,address->contact[i].Email);  
            if(flag==1)
            {
                address->index_record[i] = 1;
            }
            found = 1; 
        }     
    }
    if(found == 0)
    {
        printf("Contact Not Found\n\n");
        return 1;
    } else {
        printf("\n");
        return 0;
    } 
}

void list_contacts(struct AddressBook *address)
{
    int n=1;
    for(int i=0;i<address->contactCount;i++)
    {
        printf("%d.%s,%s,%s\n",n++,address->contact[i].Name,address->contact[i].Phone,address->contact[i].Email);
    }
    printf("\n");
}

void push_data_to_file(struct AddressBook * address, char * f_name)
{
    FILE *fptr = fopen(f_name,"w");
    if (fptr == NULL)
    {
        perror("Unable to save address book");
        return;
    }
    for(int i=0;i<address->contactCount;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",address->contact[i].Name,address->contact[i].Phone,address->contact[i].Email);
    }
    if (fclose(fptr) != 0)
    {
        perror("Error closing address book file");
    }
}

void delete_contact(struct AddressBook *address)
{
    for(int i=0; i<100; i++)
    {
        address->index_record[i] = 0;
    }
    int dc = search_contact(address,1);
    if(dc == 1)
    {
        return;
    } 
    int s;
    char yn;
    int count=0;
    for(int i=0;i<address->contactCount;i++)
    {
        if(address->index_record[i]==1)
            count++;
    }
    int ret=1;
    while(ret)
    {
        printf("Enter the s.no: ");
        scanf("%d",&s);
        if(s>0 && s<=count)
        {
            int current=0;
            for(int i=0;i<address->contactCount;i++)
            {
                if(address->index_record[i]==1)
                    current++;

                if(s==current)
                {
                    printf("Are you sure?\n");
                    printf("(y/n): ");
                    scanf(" %c",&yn);
                    if(yn=='y')
                    {
                        for(int j=i;j<address->contactCount-1;j++)
                        {
                            address->contact[j]=address->contact[j+1];
                        }
                        address->contactCount--;
                        for(int i=0; i<100; i++)
                        {
                            address->index_record[i] = 0;
                        }
                        printf("Deleted Successfully\n");
                        printf("\n");
                        ret = 0;
                    }
                    else if(yn=='n') {
                        for(int i=0; i<100; i++)
                        {
                            address->index_record[i] = 0;
                        }
                        return;
                    }
                }    
            } 
        } else {
        printf("Invalid choice try again\n"); 
        }

    }
      
}

void edit_contact(struct AddressBook *address)
{
    while(1)
    {
        int opt;
        printf("Edit Menu: \n");
        printf("1.Edit the Name\n");
        printf("2.Edit the Mobile No\n");
        printf("3.Edit the Email\n");
        printf("4.Exit\n");
        printf("Enter your choice: ");
        scanf(" %d",&opt);
        switch(opt)
        {
            case 1:
            {
                for(int i=0; i<100; i++)
                {
                    address->index_record[i] = 0;
                }
                char name[30],new_name[30];
                int s;
                printf("Enter the name: ");
                scanf(" %29[^\n]",name);
                int ret = name_verify(name);
                while(ret)
                {
                    printf("Enter the name: ");
                    scanf(" %29[^\n]",name);
                    ret = name_verify(name);        
                }
                int cr = search_by_name(address,name ,1);
                if(cr != 0)
                {
                    return;
                }
                int count=0;
                for(int i=0;i<address->contactCount;i++)
                {
                    if(address->index_record[i]==1)
                        count++;
                }
                printf("Enter the s.no: ");
                scanf("%d",&s);
                if(s<=count && s>0)
                {
                    printf("Enter the new name: ");
                    scanf(" %[^\n]",new_name);
                    ret = name_verify(new_name);
                    while(ret)
                    {
                        printf("Invalid email try again\n");
                        printf("Enter the name: ");
                        scanf(" %29[^\n]",new_name);
                        ret = name_verify(new_name);        
                    }
                    int count=0;
                    for(int i=0;i<address->contactCount;i++)
                    {
                        if(address->index_record[i]==1)
                            count++;

                        if(s==count)
                        {
                            strcpy(address->contact[i].Name,new_name);
                            break;
                        }
                    }
                    printf("Edited Successfully\n");
                    printf("\n");
                    for(int i=0; i<100; i++)
                    {
                        address->index_record[i] = 0;
                    }
                } else {
                    printf("Invalid Choice try again!\n");
                }    
                break;
            } 
            case 2:
            {
                for(int i=0; i<100; i++)
                {
                    address->index_record[i] = 0;
                }
                char mob[11],new_mob[11];
                int s;
                printf("Enter the Mobile no: ");
                scanf(" %10[^\n]",mob);
                int ret=mobile_verify(mob);
                while(ret)
                {
                    printf("Invalid please try again\n");
                    printf("Enter the Mobile no: ");
                    scanf(" %10[^\n]",mob);
                    ret = mobile_verify(mob);
                }
                int cr = search_by_phone(address,mob ,1);
                if(cr != 0)
                {
                    return;
                }
                int count=0;
                for(int i=0;i<address->contactCount;i++)
                {
                    if(address->index_record[i]==1)
                        count++;
                }
                printf("Enter the s.no: ");
                scanf("%d",&s);
                if(s<=count && s>0)
                {
                    printf("Enter the new Mobile no: ");
                    scanf(" %10[^\n]",new_mob);
                    ret=mobile_verify(new_mob);
                    while(ret)
                    {
                        printf("Invalid please try again\n");
                        printf("Enter the new Mobile no: ");
                        scanf(" %10[^\n]",new_mob);
                        ret = mobile_verify(new_mob);
                    }
                    int count=0;
                    for(int i=0;i<address->contactCount;i++)
                    {
                        if(address->index_record[i]==1)
                            count++;

                        if(s==count)
                        {
                            strcpy(address->contact[i].Phone,new_mob);
                            break;
                        }
                    } 
                    for(int i=0; i<100; i++)
                    {
                        address->index_record[i] = 0;
                    }
                    printf("Edited Successfully\n");
                    printf("\n");
                } else {
                    printf("Invalid Choice try again\n");
                }
                break;
            } 
            case 3:
            {
                for(int i=0; i<100; i++)
                {
                    address->index_record[i] = 0;
                }
                char gmail[30],new_gmail[30];
                int s;
                printf("Enter the gmail: ");
                scanf(" %29[^\n]",gmail);
                int ret = gmail_verify(gmail);
                while(ret)
                {
                    printf("Invalid email try again\n");
                    printf("Enter the email: ");
                    scanf(" %29[^\n]",gmail);
                    ret = gmail_verify(gmail);        
                }
                int cr = search_by_gmail(address,gmail ,1);
                if(cr != 0)
                {
                    return;
                }
                int count=0;
                for(int i=0;i<address->contactCount;i++)
                {
                    if(address->index_record[i]==1)
                        count++;
                }
                printf("Enter the s.no: ");
                scanf("%d",&s);
                if(s<=count && s>0)
                {
                    printf("Enter the new gmail: ");
                    scanf(" %29[^\n]",new_gmail);
                    ret = gmail_verify(new_gmail);
                    while(ret)
                    {
                        printf("Invalid email try again\n");
                        printf("Enter the new email: ");
                        scanf(" %29[^\n]",new_gmail);
                        ret = gmail_verify(new_gmail);        
                    }
                    int count=0;
                    for(int i=0;i<address->contactCount;i++)
                    {
                        if(address->index_record[i]==1)
                            count++;

                        if(s==count)
                        {
                            strcpy(address->contact[i].Email,new_gmail);
                            break;
                        }
                    }    
                    for(int i=0; i<100; i++)
                    {
                        address->index_record[i] = 0;
                    }
                    printf("Edited Successfully\n");
                    printf("\n");
                } else {
                        printf("Invalid Choice try again!");
                    }
                break; 
            }
            case 4:
                printf("\n");
                return;
            default:
                printf("Invalid Choice try again\n");
        }
    }
}
