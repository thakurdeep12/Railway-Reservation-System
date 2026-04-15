#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int ticketID;
    char date[20];
    char train[50];
    char name[50];
    char source[50];
    char destination[50];
    int age;
    char gender[10];
    char seatPref[20];
    char idProof[30];
    char classPref[20];
    int coachNo;
    int seatNo;
    struct node *next;
} node;

typedef struct LL {
    node *last;
} LL;

int isSeatBooked(LL *l, int coach, int seat) {
    if (l->last == NULL)
        return 0;

    node *p = l->last->next;

    do {
        if (p->coachNo == coach && p->seatNo == seat)
            return 1;
        p = p->next;
    } while (p != l->last->next);

    return 0;
}

void insertbegin(LL *l) {
    node *newrec = (node*)malloc(sizeof(node));
    int choice;

    static int ticketCounter = 1000;
    newrec->ticketID = ticketCounter++;

    printf("Enter Date (DD/MM/YYYY): ");
    scanf("%s", newrec->date);
    
    printf("\nSelect Source:\n1. Chhatrapati Shivaji Maharaj Terminus\n2. Dadar Terminus\n3. Lokmanya Tilak Terminus\n4. Bandra Terminus\nChoice: ");
    scanf("%d", &choice);
    if (choice == 1) strcpy(newrec->source, "Chhatrapati Shivaji Maharaj Terminus");
    else if (choice == 2) strcpy(newrec->source, "Dadar Terminus");
    else if (choice == 3) strcpy(newrec->source, "Lokmanya Tilak Terminus");
    else strcpy(newrec->source, "Bandra Terminus");

    printf("\nSelect Destination:\n1. Benguluru Junction \n2. Pune Junction \n3. Chennai Central\n4. Hyderabad Junction\nChoice: ");
    scanf("%d", &choice);
    if (choice == 1) strcpy(newrec->destination, "Benguluru Junction");
    else if (choice == 2) strcpy(newrec->destination, "Pune Junction");
    else if (choice == 3) strcpy(newrec->destination, "Chennai Central");
    else strcpy(newrec->destination, "Hyderabad Junction");

    printf("\nSelect Train:\n1. Udyan Express\n2. Konark Express\n3. Chalukya Express\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) strcpy(newrec->train, "Udyan Express");
    else if (choice == 2) strcpy(newrec->train, "Konark Express");
    else strcpy(newrec->train, "Chalukya Expressr");

    printf("\nSelect Class:\n1. Sleeper\n2. Third AC\n3. Second AC\n4. First AC\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) strcpy(newrec->classPref, "Sleeper");
    else if (choice == 2) strcpy(newrec->classPref, "Third AC");
    else if (choice == 3) strcpy(newrec->classPref, "Second AC");
    else strcpy(newrec->classPref, "First AC");
    printf("-------------Personal Details---------------");
    printf("\nEnter Name: ");
    scanf(" %[^\n]", newrec->name);

    printf("Enter Age: ");
    scanf("%d", &newrec->age);

    printf("Enter Gender: ");
    scanf("%s", newrec->gender);

    printf("\nSelect ID Proof:\n1. Aadhar Card\n2. PAN Card\n3. Driving License\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) strcpy(newrec->idProof, "Aadhar");
    else if (choice == 2) strcpy(newrec->idProof, "PAN");
    else strcpy(newrec->idProof, "DL");

    char idNumber[30];
    printf("Enter ID Number: ");
    scanf("%s", idNumber);

    printf("\nSeat Preference:\n1. Lower\n2. Middle\n3. Upper\n4. Side Lower\n5. Side Upper\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) strcpy(newrec->seatPref, "Lower");
        else if (choice == 3) strcpy(newrec->seatPref, "Middle");
    else if (choice == 3) strcpy(newrec->seatPref, "Upper");
    else if (choice == 4) strcpy(newrec->seatPref, "SideLower");
    else strcpy(newrec->seatPref, "SideUpper");

    int coach = 1, seat = 1;

    while (isSeatBooked(l, coach, seat)) {
        seat++;
        if (seat > 50) {
            coach++;
            seat = 1;
        }
    }

    newrec->coachNo = coach;
    newrec->seatNo = seat;

    if (l->last == NULL) {
        newrec->next = newrec;
        l->last = newrec;
    } else {
        newrec->next = l->last->next;
        l->last->next = newrec;
    }

    printf("\nBooking Successful!");
    printf("\nFrom %s to %s via %s", newrec->source, newrec->destination, newrec->train);
    printf("\nTicket ID: %d", newrec->ticketID);
    printf("\nCoach: %d | Seat: %d\n", coach, seat);
}

void deleteByTicketID(LL *l, int id) {
    if (l->last == NULL) {
        printf("\nList is empty");
        return;
    }

    node *curr = l->last->next;
    node *prev = l->last;

    do {
        if (curr->ticketID == id) {

            if (curr == prev) {
                l->last = NULL;
            } else {
                prev->next = curr->next;

                if (curr == l->last)
                    l->last = prev;
            }

            printf("\nTicket %d cancelled successfully\n", id);
            free(curr);
            return;
        }

        prev = curr;
        curr = curr->next;

    } while (curr != l->last->next);

    printf("\nTicket ID not found\n");
}

void display(LL *l) {
    if (l->last == NULL) {
        printf("\nNo passengers.\n");
        return;
    }

    node *p = l->last->next;

    do {
        printf("\nID:%d | %s | %s | Age:%d | %s | Coach:%d Seat:%d | %s",
               p->ticketID, p->name, p->train, p->age,
               p->classPref, p->coachNo, p->seatNo, p->date);
        p = p->next;
    } while (p != l->last->next);

    printf("\n");
}

int main() {
    int ch, id;
    LL l;
    l.last = NULL;

    printf("--- RAILWAY RESERVATION MENU ---");
    printf("\n1. Book Ticket\n2. Cancel Ticket\n3. Display\n4. Exit");

    while (1) {
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        if (ch == 4)
            break;

        switch (ch) {
            case 1:
                insertbegin(&l);
                break;

            case 2:
                printf("Enter Ticket ID: ");
                scanf("%d", &id);
                deleteByTicketID(&l, id);
                break;

            case 3:
                display(&l);
                break;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
