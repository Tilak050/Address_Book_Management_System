#include"addressbook.h"
int main()
{
    struct AddressBook address = {0};
    pull_file_data(&address,"database.csv");
    int opt;
    do
    {        
        printf("Address Book Menu: \n");
        printf("1.Add contact\n");
        printf("2.Search Contact\n");
        printf("3.Delete Contact\n");
        printf("4.Edit Contact\n");
        printf("5.List contacts\n");
        printf("6.Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &opt) != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Invalid input. Please enter a number.\n");
            opt = 0;
            continue;
        }
        switch(opt)
        {
            case 1:
                add_contact(&address);
                break;
            case 2:
                search_contact(&address,0);
                break;
            case 3:
                delete_contact(&address);
                break;
            case 4:
                edit_contact(&address);
                break;
            case 5:
                list_contacts(&address);
                break;
            case 6:
                printf("Saving and exiting...\n");
                push_data_to_file(&address, "database.csv");
                break;           
            default:
                printf("Invalid Entry please try again");          
            
        }


    } while(opt!=6);
    return 0;
    
}
