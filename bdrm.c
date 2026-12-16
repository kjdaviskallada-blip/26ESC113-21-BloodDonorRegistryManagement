

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

struct Donor
{
    int sno;
    char name[50];
    char bloodgroup[10];
    char phone[20];
};

int validBloodGroup(char bg[])
{
    char *groups[] = {
        "A+", "A-", "B+", "B-",
        "AB+", "AB-", "O+", "O-"
    };

    int i;

    for(i = 0; i < 8; i++)
    {
        if(strcmp(bg, groups[i]) == 0)
            return 1;
    }

    return 0;
}

int validPhone(char phone[])
{
    int i;

    if(strlen(phone) != 10)
        return 0;

    for(i = 0; i < 10; i++)
    {
        if(!isdigit((unsigned char)phone[i]))
            return 0;
    }

    return 1;
}

int main()
{
    struct Donor d[MAX];
    int count = 0;
    int choice, searchno, found, i;
    int viewChoice;
    char bg[10];

    do
    {
        printf("\n===== BLOOD DONOR REGISTRY =====\n");
        printf("1. Add New Donor\n");
        printf("2. View Donors\n");
        printf("3. Search Donor by S.No.\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:

                if(count < MAX)
                {
                    d[count].sno = count + 1;

                    printf("Enter donor name: ");
                    scanf(" %49[^\n]", d[count].name);

                    do
                    {
                        printf("Enter blood group: ");
                        scanf("%9s", bg);

                        if(!validBloodGroup(bg))
                            printf("Invalid blood group! Try again.\n");

                    } while(!validBloodGroup(bg));

                    strcpy(d[count].bloodgroup, bg);

                    do
                    {
                        printf("Enter 10-digit phone number: ");
                        scanf("%19s", d[count].phone);

                        if(!validPhone(d[count].phone))
                            printf("Invalid phone number! Try again.\n");

                    } while(!validPhone(d[count].phone));

                    count++;

                    printf("Donor added successfully!\n");
                    printf("Serial Number: %d\n", count);
                }
                else
                {
                    printf("Donor storage is full!\n");
                }

                break;

            case 2:

                if(count == 0)
                {
                    printf("No donor records found!\n");
                }
                else
                {
                    printf("\n1. View All Donors\n");
                    printf("2. Filter by Blood Group\n");
                    printf("Enter your choice: ");
                    scanf("%d", &viewChoice);

                    if(viewChoice == 1)
                    {
                        for(i = 0; i < count; i++)
                        {
                            printf("\nSerial Number: %d\n", d[i].sno);
                            printf("Name: %s\n", d[i].name);
                            printf("Blood Group: %s\n", d[i].bloodgroup);
                            printf("Phone: %s\n", d[i].phone);
                        }
                    }
                    else if(viewChoice == 2)
                    {
                        do
                        {
                            printf("Enter blood group to filter: ");
                            scanf("%9s", bg);

                            if(!validBloodGroup(bg))
                                printf("Invalid blood group! Try again.\n");

                        } while(!validBloodGroup(bg));

                        found = 0;

                        for(i = 0; i < count; i++)
                        {
                            if(strcmp(d[i].bloodgroup, bg) == 0)
                            {
                                printf("\nSerial Number: %d\n", d[i].sno);
                                printf("Name: %s\n", d[i].name);
                                printf("Blood Group: %s\n", d[i].bloodgroup);
                                printf("Phone: %s\n", d[i].phone);

                                found = 1;
                            }
                        }

                        if(found == 0)
                            printf("No donors found with blood group %s.\n", bg);
                    }
                    else
                    {
                        printf("Invalid view choice!\n");
                    }
                }

                break;

            case 3:

                printf("Enter donor S.No. to search: ");
                scanf("%d", &searchno);

                found = 0;

                for(i = 0; i < count; i++)
                {
                    if(d[i].sno == searchno)
                    {
                        printf("\nDonor Found!\n");
                        printf("Serial Number: %d\n", d[i].sno);
                        printf("Name: %s\n", d[i].name);
                        printf("Blood Group: %s\n", d[i].bloodgroup);
                        printf("Phone: %s\n", d[i].phone);

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                    printf("Donor not found!\n");

                break;

            case 4:

                printf("Thank you for using Blood Donor Registry!\n");
                break;

            default:

                printf("Invalid choice! Please try again.\n");
        }

    } while(choice != 4);

    return 0;
}







































