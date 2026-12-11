#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Required Function Prototypes
void displaySessionMenu();
double getSessionRate(int sessionCode);
bool validParticipants(int participants);
double calculateSubtotal(double rate, int participants);
double calculateDiscount(double subtotal, int participants);
double calculateWeekendSurcharge(double amountAfterDiscount, char saturday);
void displayBookingSummary(string bookingRef, string sessionName, int participants, double subtotal, double discount, double surcharge, double finalTotal);

int main() {
    string bookingRef, sessionName;
    int sessionCode, participants;
    char isSaturday;

    cout << "Booking reference: ";
    getline(cin, bookingRef);

    displaySessionMenu();
    cout << "Session code: ";
    cin >> sessionCode;

    // Validation for session name
    if (sessionCode == 1) sessionName = "Yoga Fundamentals";
    else if (sessionCode == 2) sessionName = "Strength Circuit";
    else if (sessionCode == 3) sessionName = "Stress Management";
    else { cout << "Invalid session code." << endl; return 1; }

    double rate = getSessionRate(sessionCode);

    cout << "Participants (1-12): ";
    cin >> participants;
    if (!validParticipants(participants)) {
        cout << "Invalid number of participants." << endl;
        return 1;
    }

    cout << "Saturday booking? (Y/N): ";
    cin >> isSaturday;
    isSaturday = toupper(isSaturday);

    // Calculations
    double subtotal = calculateSubtotal(rate, participants);
    double discount = calculateDiscount(subtotal, participants);
    double amountAfterDiscount = subtotal - discount;
    double surcharge = calculateWeekendSurcharge(amountAfterDiscount, isSaturday);
    double finalTotal = amountAfterDiscount + surcharge;

    displayBookingSummary(bookingRef, sessionName, participants, subtotal, discount, surcharge, finalTotal);
    return 0;
}

void displaySessionMenu() {
    cout << "1. Yoga Fundamentals - R75" << endl;
    cout << "2. Strength Circuit - R110" << endl;
    cout << "3. Stress Management - R90" << endl;
}

double getSessionRate(int sessionCode) {
    if (sessionCode == 1) return 75.0;
    if (sessionCode == 2) return 110.0;
    if (sessionCode == 3) return 90.0;
    return 0.0;
}

bool validParticipants(int participants) {
    return (participants >= 1 && participants <= 12);
}

double calculateSubtotal(double rate, int participants) {
    return rate * participants;
}

double calculateDiscount(double subtotal, int participants) {
    if (participants >= 8) return subtotal * 0.10;
    return 0.0;
}

double calculateWeekendSurcharge(double amountAfterDiscount, char saturday) {
    if (saturday == 'Y') return amountAfterDiscount * 0.15;
    return 0.0;
}

void displayBookingSummary(string bookingRef, string sessionName, int participants, double subtotal, double discount, double surcharge, double finalTotal) {
    double costPerParticipant = finalTotal / participants;
    cout << "\n========== VUKAFIT BOOKING SUMMARY ==========\n";
    cout << fixed << setprecision(2);
    cout << "Booking Ref" << ": " << bookingRef << "\n";
    cout << "Session" << ": " << sessionName << "\n";
    cout << "Participants" << ": " << participants << "\n";
    cout << "Subtotal" << ": R" << subtotal << "\n";
    cout << "Group Discount" << ": R" << discount << "\n";
    cout << "Weekend Surcharge" << ": R" << surcharge << "\n";
    cout << "Final Total" << ": R" << finalTotal << "\n";
    cout << "Cost per Participant" << ": R" << costPerParticipant << "\n";
    cout << "======================================= " "\n";
}
