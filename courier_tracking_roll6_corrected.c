#include <stdio.h>

#define MAX_PARCELS 50
#define NAME_LENGTH 50

typedef struct
{
    int sno;
    char sender[NAME_LENGTH];
    char receiver[NAME_LENGTH];
    float weight;
    int charge;
} Parcel;

/* Remove unwanted characters left in the input buffer. */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* Keep reading until the end of the line. */
    }
}

/* Read a name, including spaces. */
void readName(const char prompt[], char name[])
{
    int i = 0;
    int ch;

    printf("%s", prompt);

    while ((ch = getchar()) != '\n' && ch != EOF && i < NAME_LENGTH - 1)
    {
        name[i] = (char)ch;
        i++;
    }

    name[i] = '\0';

    /* If the name was longer than the array, discard the remaining input. */
    if (ch != '\n' && ch != EOF)
    {
        clearInputBuffer();
    }
}

/* ₹50 for up to 1 kg; ₹20 for every additional kg or part of a kg. */
int calculateCharge(float weight)
{
    int extraKg = 0;

    if (weight > 1.0f)
    {
        extraKg = (int)(weight - 1.0f);

        if ((weight - 1.0f) > extraKg)
        {
            extraKg++;
        }
    }

    return 50 + (extraKg * 20);
}

void bookParcel(Parcel parcels[], int *count)
{
    Parcel newParcel;

    if (*count >= MAX_PARCELS)
    {
        printf("\nParcel storage is full. Cannot book another parcel.\n");
        return;
    }

    newParcel.sno = *count + 1;

    readName("Enter sender name: ", newParcel.sender);
    readName("Enter receiver name: ", newParcel.receiver);

    printf("Enter parcel weight in kg: ");

    while (scanf("%f", &newParcel.weight) != 1 || newParcel.weight <= 0)
    {
        printf("Invalid weight. Enter a positive number: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    newParcel.charge = calculateCharge(newParcel.weight);

    parcels[*count] = newParcel;
    (*count)++;

    printf("\nParcel booked successfully!\n");
    printf("Assigned S.No. : %d\n", newParcel.sno);
    printf("Courier charge : Rs. %d\n", newParcel.charge);
}

void viewAllParcels(const Parcel parcels[], int count)
{
    int i;
    int totalCollection = 0;

    if (count == 0)
    {
        printf("\nNo parcels have been booked yet.\n");
        printf("Total collection: Rs. 0\n");
        return;
    }

    printf("\n-------------------- ALL PARCELS --------------------\n");
    printf("%-6s %-18s %-18s %-10s %-10s\n",
           "S.No.", "Sender", "Receiver", "Weight", "Charge");
    printf("-----------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-6d %-18.18s %-18.18s %-10.2f Rs. %-6d\n",
               parcels[i].sno,
               parcels[i].sender,
               parcels[i].receiver,
               parcels[i].weight,
               parcels[i].charge);

        totalCollection = totalCollection + parcels[i].charge;
    }

    printf("-----------------------------------------------------\n");
    printf("Total collection: Rs. %d\n", totalCollection);
}

void searchParcel(const Parcel parcels[], int count)
{
    int wanted;
    int i;

    if (count == 0)
    {
        printf("\nNo parcels are available to search.\n");
        return;
    }

    printf("Enter parcel S.No. to search: ");

    if (scanf("%d", &wanted) != 1)
    {
        printf("Invalid serial number. Please enter an integer.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (i = 0; i < count; i++)
    {
        if (parcels[i].sno == wanted)
        {
            printf("\nParcel found!\n");
            printf("S.No.          : %d\n", parcels[i].sno);
            printf("Sender         : %s\n", parcels[i].sender);
            printf("Receiver       : %s\n", parcels[i].receiver);
            printf("Weight         : %.2f kg\n", parcels[i].weight);
            printf("Courier charge : Rs. %d\n", parcels[i].charge);
            return;
        }
    }

    printf("No parcel exists with S.No. %d.\n", wanted);
}

int main(void)
{
    Parcel parcels[MAX_PARCELS];
    int count = 0;
    int choice = 0;

    do
    {
        printf("\n========== COURIER TRACKING SYSTEM ==========\n");
        printf("1. Book Parcel\n");
        printf("2. View All Parcels\n");
        printf("3. Search Parcel by S.No.\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a menu number.\n");
            clearInputBuffer();
            choice = 0;
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
            case 1:
                bookParcel(parcels, &count);
                break;

            case 2:
                viewAllParcels(parcels, count);
                break;

            case 3:
                searchParcel(parcels, count);
                break;

            case 4:
                printf("\nThank you for using the Courier Tracking System.\n");
                break;

            default:
                printf("\nInvalid choice. Please select 1 to 4.\n");
        }

    } while (choice != 4);

    return 0;
}
