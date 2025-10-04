#include <stdio.h>
#include <string.h>
#include <conio.h>

struct vehicleInfo
{
    int ID[10];
    char vehicleName[100];
    char ManuFacName[100];
    char issuedDate[100];
};
struct login_details
{
    char userName[100];
    char passWord[100];
};

int menu(struct vehicleInfo vehicles[], struct login_details update[]);
int is_Name_Valid(char name[]);
int is_Valid_Data(char name[]);
void addVehicleInDataBase(struct vehicleInfo vehicles[]);
void searchVehicles(struct vehicleInfo vehicles[]);
void viewVehicles(struct vehicleInfo vehicles[]);
void deleteVehicles(struct vehicleInfo vehicles[]);
void updateCredential(struct login_details update[]);
void head_message(void);
void print_Message_in_Center(char str[]);
void welcome_message(void);

int main(void)
{
    int any_key, is_ok;
    is_ok = 0;

    struct vehicleInfo vehicles[100];
    struct login_details update = {"DMIM", "isthebest"};
    char temp_username[100], temp_password[100];
    do
    {
        head_message();
        print_Message_in_Center("LOGIN");
        printf("\n\n\n");

        printf("\t\t    Username :");
        scanf("\n%[^\n]s", temp_username);
        printf("\t\t    Password :");
        scanf("\n%[^\n]s", temp_password);

        if ((0 == strcmp(temp_username, update.userName)) && ((strcmp(temp_password, update.passWord)) == 0))
        {
            is_ok = 1;
            head_message();
            print_Message_in_Center("CSE103 Project ");
            welcome_message();
            printf("Enter any key to continue....");

            any_key = getch();
            printf("\n");

            menu(vehicles, &update);
        }
        else
            printf("\t\t    Invalid deatails\n\t\t    Try again.\n\n\n");
    } while (is_ok == 0);
    return 0;
}

int is_Name_Valid(char name[])
{
    int i, count, ok_or_not;
    count = 0;
    ok_or_not = 0;
    for (i = 0; name[i] != '\0'; i++)
    {
        if (name[i] >= 'a' && name[i] <= 'z')
        {
            count++;
            ok_or_not = 1;
        }
        else if (name[i] >= 'A' && name[i] <= 'Z')
        {
            count++;
            ok_or_not = 1;
        }

        else if (name[i] == ' ')
        {
            ok_or_not = 1;
        }
        else
        {
            ok_or_not = 0;
            break;
        }
    }
    if (count != 0 && ok_or_not == 1)
    {
        return 1;
    }
    else
        return 0;
}

int is_Valid_Data(char date[])
{
    int day, month, year, i;
    day = 0;
    month = 0;
    year = 0;

    for (i = 0; date[i] != '/'; i++)
    {
        day = day * 10 + (date[i] - '0');
    }
    i++;
    for (; date[i] != '/'; i++)
    {
        month = month * 10 + (date[i] - '0');
    }
    i++;
    for (; date[i] != '\0'; i++)
    {
        year = year * 10 + (date[i] - '0');
    }

    if (year > 1900)
    {
        if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12)
        {
            if (day >= 1 && day <= 31)
                return 1;
            else
                return 0;
        }
        else if (month == 4 || month == 6 || month == 9 || month == 11)
        {
            if (day >= 1 && day <= 30)
                return 1;
            else
                return 0;
        }
        else if (month == 2)
        {
            if (year % 4 == 0 && year % 100 != 0)
            {
                if (day >= 1 && day <= 29)
                    return 1;
                else
                    return 0;
            }
            else if (year % 400 == 0)
            {
                if (day >= 1 && day <= 29)
                    return 1;
                else
                    return 0;
            }
            else
            {
                if (day >= 1 && day <= 28)
                    return 1;
                else
                    return 0;
            }
        }
        else
            return 0;
    }
    else
        return 0;
}

int menu(struct vehicleInfo vehicles[], struct login_details update[])
{
    int choice;
    choice = 0;
    while (choice != 6)
    {
        head_message();
        print_Message_in_Center("MAIN MENU");

        printf("\t\t    1.Add Vehicles\n");
        printf("\t\t    2.Search Vehicles\n");
        printf("\t\t    3.View Vehicles\n");
        printf("\t\t    4.Delete Vehicles\n");
        printf("\t\t    5.Update Password\n");
        printf("\t\t    6.Exit\n\n");
        printf("\t\t    Enter Choice:");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addVehicleInDataBase(vehicles);
            break;
        case 2:
            searchVehicles(vehicles);
            break;
        case 3:
            viewVehicles(vehicles);
            break;
        case 4:
            deleteVehicles(vehicles);
            break;
        case 5:
            updateCredential(update);
            break;
        case 6:
            printf("\n\n\t\t    Thank you!!!");
            return 0;

        default:
            printf("\t\t    Invalid Input.So,Programme exited!\nTry Again.\nThank you!!");
        }
    }
    return 0;
}

void addVehicleInDataBase(struct vehicleInfo vehicles[])
{
    int i, name_valid, Manu_name_valid, date_valid, j, id_valid;
    id_valid = 0;
    name_valid = 0;
    Manu_name_valid = 0;
    date_valid = 0;
    j = 0;

    head_message();
    print_Message_in_Center("ADD NEW VEHICLE");

    printf("\t\t    ENTER VEHICLE DETAILS BELOW:\n");
    printf("\t\t    ---------------------------------------------------------------------------\n\n");
    do
    {
        printf("\t\t    Vehicle ID No = ");
        scanf("%d", &i);

        if (strlen(vehicles[i - 1].vehicleName) != 0)
            id_valid = 0;
        else if (strlen(vehicles[i].vehicleName) != 0)
            id_valid = 0;
        else if (*vehicles[i - 2].ID == i - 1)
            id_valid = 1;

        if (id_valid == 0)
            printf("\n\t\t    Invalid ID.Try again!\n\n");
    } while (id_valid != 1);
    *vehicles[i - 1].ID = i;
    printf("\n");
    do
    {
        printf("\t\t    Vehicle Name = ");
        scanf("\n%[^\n]s", vehicles[i - 1].vehicleName);

        name_valid = is_Name_Valid(vehicles[i - 1].vehicleName);
        if (name_valid != 1)
            printf("\t\t    Invalid Input! Please try again.\n\n");
    } while (name_valid != 1);
    printf("\n");
    do
    {
        printf("\t\t    Vehicle Manufacturer Name = ");
        scanf("\n%[^\n]s", vehicles[i - 1].ManuFacName);

        Manu_name_valid = is_Name_Valid(vehicles[i - 1].ManuFacName);
        if (Manu_name_valid != 1)
            printf("\t\t    Invalid Input! Please try again.\n\n");
    } while (Manu_name_valid != 1);
    printf("\n");
    do
    {
        printf("\t\t    Vehicle issued date by Manufacturer(day/month/year): ");
        scanf("\n%[^\n]s", vehicles[i - 1].issuedDate);

        date_valid = is_Valid_Data(vehicles[i - 1].issuedDate);
        if (date_valid != 1)
            printf("\t\t    Invalid Input! Please try again.\n\n");
    } while (date_valid != 1);

    printf("\n\t\t    Vehicle has been added successfully..\n\n");
    if (strcmp((vehicles[i - 2].vehicleName), "delete") == 0 && i > 1)
    {
        *vehicles[i - 2].ID = *vehicles[i - 1].ID;
        strcpy(vehicles[i - 2].vehicleName, vehicles[i - 1].vehicleName);
        strcpy(vehicles[i - 2].ManuFacName, vehicles[i - 1].ManuFacName);
        strcpy(vehicles[i - 2].issuedDate, vehicles[i - 1].issuedDate);
        strcpy((vehicles[i - 1].vehicleName), "delete");
    }
}

void searchVehicles(struct vehicleInfo vehicles[])
{
    char search_name[100];
    int cmp_num, i, location;
    cmp_num = 0;
    i = 1;
    location = 0;
    char any_key;
    head_message();
    print_Message_in_Center("SEARCH VEHICLE");
    printf("\t\t    Enter vehicle name to search = ");
    scanf("\n%[^\n]s", search_name);
    while (strlen(vehicles[i - 1].vehicleName))
    {
        if (!strcmp(vehicles[i - 1].vehicleName, search_name))
        {
            location = i;
            printf("\n\t\t    Vehicle ID No = %d\n", *vehicles[location - 1].ID);
            printf("\t\t    Vehicle Name = %s\n", (vehicles[location - 1].vehicleName));
            printf("\t\t    Vehicle Manufacturer Name = %s\n", (vehicles[location - 1].ManuFacName));
            printf("\t\t    Vehicle issued date by Manufacturer(day/month/year): %s\n", (vehicles[location - 1].issuedDate));
        }
        i++;
    }

    if (location == 0)
        printf("\n\t\t    No Record");

    printf("\n\n\t\t    Press any key to go to main menu.....");
    any_key = getch();
}

void viewVehicles(struct vehicleInfo vehicles[])
{
    int i = 1;
    int count;
    count = 0;
    char ch;

    head_message();
    print_Message_in_Center("VIEW VEHICLE DETAILS");

    while (strlen(vehicles[i - 1].vehicleName))
    {
        if (!strcmp((vehicles[i - 1].vehicleName), "delete"))
        {
            i++;
            continue;
        }
        count++;
        printf("\n\t\t    Vehicle Count = %d\n", count);
        printf("\n\t\t    Vehicle ID No = %d\n", *vehicles[i - 1].ID);
        printf("\t\t    Vehicle Name = %s\n", (vehicles[i - 1].vehicleName));
        printf("\t\t    Vehicle Manufacturer Name = %s\n", (vehicles[i - 1].ManuFacName));
        printf("\t\t    Vehicle issued date by Manufacturer(day/month/year): %s\n", (vehicles[i - 1].issuedDate));
        i++;
    }
    if (count == 0)
        printf("\t\t    No Record\n\n");
    printf("\n\t\t    Enter any key to go to main menu...");
    ch = getch();
    printf("\n\n\n");
}

void deleteVehicles(struct vehicleInfo vehicles[])
{
    int delete_id, i, location;
    location = -1;
    i = 0;
    head_message();
    print_Message_in_Center("DELETE VEHICLE DETAILS");
    printf("\t\t    Enter Vehicle ID NO. to delete :");
    scanf("%d", &delete_id);
    while (strlen(vehicles[i].vehicleName))
    {
        if (delete_id == (*vehicles[i].ID))
        {
            location = i;
            break;
        }
        i++;
    }
    if (location == -1)
    {
        printf("\n\t\t    Given Input ID is not registered!Try again!\n");
        return;
    }
    while (strlen(vehicles[location + 1].vehicleName))
    {
        *vehicles[location].ID = *vehicles[location + 1].ID;
        strcpy(vehicles[location].vehicleName, vehicles[location + 1].vehicleName);
        strcpy(vehicles[location].ManuFacName, vehicles[location + 1].ManuFacName);
        strcpy(vehicles[location].issuedDate, vehicles[location + 1].issuedDate);
        location++;
    }

    strcpy(vehicles[location].vehicleName, "delete");
}

void updateCredential(struct login_details update[])
{
    char ch;
    head_message();
    print_Message_in_Center("UPDATE CREDENTIAL");
    printf("\t\t    New Username :");
    scanf("\n%[^\n]s", update->userName);
    printf("\n\t\t    New Password :");
    scanf("\n%[^\n]s", update->passWord);
    printf("\n\n\t\t    Your Password has been changed successfully!\n\n");
    printf("\t\t    Login again-->");

    ch = getch();
    printf("\n\n\n");
    do
    {
        head_message();
        print_Message_in_Center("LOGIN");
        char temp_username[100], temp_password[100];
        printf("\t\t    Username :");
        scanf("\n%[^\n]s", temp_username);
        printf("\t\t    Password :");
        scanf("\n%[^\n]s", temp_password);

        if ((0 == strcmp(temp_username, update->userName)) && (0 == strcmp(temp_password, update->passWord)))
        {
            return;
        }
    } while (1 > 0);
}

void head_message(void)
{
    printf("\n\t\t   <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("\t\t   <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("\t\t   <~><~><~><~>                                                <~><~><~><~><~>\n");
    printf("\t\t   <~><~><~><~>          Vehicle Management System             <~><~><~><~><~>\n");
    printf("\t\t   <~><~><~><~>                                                <~><~><~><~><~>\n");
    printf("\t\t   <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("\t\t   <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("\n");
}

void print_Message_in_Center(char str[])
{
    printf("\t\t   <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n");
    printf("\n");
    printf("\t\t\t\t\t\t     %s\n", str);
    printf("\n");
    printf("\t\t   <~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\n\n\n");
}

void welcome_message(void)
{
    printf("\n\n\n");
    printf("\t\t\t<~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\t\t\n\n");
    printf("\t\t\t\t<~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\t\t\n");
    printf("\t\t\t\t<~>\t\t  WELCOME\t\t  <~>\t\t\n");
    printf("\t\t\t\t<~>\t\t    TO \t\t\t  <~>\t\t\n");
    printf("\t\t\t\t<~>\t\t  VEHICLE\t\t  <~>\t\t\n");
    printf("\t\t\t\t<~>\t        MANAGEMENT\t\t  <~>\n");
    printf("\t\t\t\t<~>\t\t  SYSTEM\t\t  <~>\t\t\n");
    printf("\t\t\t\t<~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\t\t\n\n");
    printf("\t\t\t<~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~><~>\t\t\n\n");
}
