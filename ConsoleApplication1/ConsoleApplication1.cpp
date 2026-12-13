#include<iostream>
#include<string>
using namespace std;

enum Product { PASTRIES = 1, COOKIES, CAKES };

string productNames[] = { "", "PASTRIES", "COOKIES", "CAKES" };
double prices[] = { 0, 600, 400, 800 };

struct Order {
    string customer;
    string product;
    int quantity;
    double total;
    double payable;
};

Order orders[10];
int orderCount = 0;

int stock[] = { 0, 20, 30, 15 };

void displayWelcome() {
    cout << "============================\n";
    cout << "      BUTTER CUP BAKERY\n";
    cout << "============================\n";
    cout << "PASTRIES / COOKIES / CAKES\n";
    cout << "Open daily: 1 PM to 8 PM\n";
}

void showMenu() {
    cout << "\n1. PASTRIES - 600 Rs";
    cout << "\n2. COOKIES  - 400 Rs";
    cout << "\n3. CAKES    - 800 Rs\n";

    cout << "\nCURRENT STOCK\n";
    cout << "Pastries: " << stock[1] << endl;
    cout << "Cookies: " << stock[2] << endl;
    cout << "Cakes: " << stock[3] << endl;
}

void placeOrder() {
    string customer;
    int choice, quantity;
    char member;
    cout << "\nEnter customer name: ";
    cin.ignore();
    getline(cin, customer);

    showMenu();
    cout << "\nChoose product (1-3): ";
    cin >> choice;
    if (choice < 1 || choice > 3) {
        cout << "Invalid product!\n";
        return;
    }
    cout << "Enter quantity: ";
    cin >> quantity;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid quantity!\n";
        return;
    }
    if (quantity <= 0) {
        cout << "Quantity must be positive!\n";
        return;
    }
    if (quantity > stock[choice]) {
        cout << "Not enough stock!\n";
        return;
    }

    double total = prices[choice] * quantity;

    cout << "Are you a member? (y/n): ";
    cin >> member;

    double discount = 0;

    if (quantity >= 10)
        discount += 10;

    if (member == 'y' || member == 'Y')
        discount += 5;

    if (total > 5000)
        discount += 10;

    if (discount > 25)
        discount = 25;

    double discountAmount = total * discount / 100;
    double payable = total - discountAmount;

    cout << "\n========== RECEIPT ==========\n";
    cout << "Customer: " << customer << endl;
    cout << "Product: " << productNames[choice] << endl;
    cout << "Price: " << prices[choice] << endl;
    cout << "Quantity: " << quantity << endl;
    cout << "Total: " << total << endl;
    cout << "Discount: " << discount << "%\n";
    cout << "Discount Amount: " << discountAmount << endl;
    cout << "Amount Payable: " << payable << " Rs\n";

    if (total > 5000)
        cout << "FREE DELIVERY!\n";
    else
        cout << "Delivery charges apply.\n";

    stock[choice] -= quantity;

    cout << "Remaining Stock: " << stock[choice] << endl;

    if (stock[choice] < 2)
        cout << "WARNING: LOW STOCK!\n";

    if (orderCount < 10) {
        orders[orderCount].customer = customer;
        orders[orderCount].product = productNames[choice];
        orders[orderCount].quantity = quantity;
        orders[orderCount].total = total;
        orders[orderCount].payable = payable;

        orderCount++;
        cout << "Order saved successfully!\n";
    }
    else {
        cout << "Order history is full!\n";
    }
}

void viewHistory() {

    if (orderCount == 0) {
        cout << "\nNo orders yet!\n";
        return;
    }

    cout << "\n========== ORDER HISTORY ==========\n";

    double revenue = 0;

    for (int i = 0; i < orderCount; i++) {

        cout << "\nCustomer: " << orders[i].customer;
        cout << "\nProduct: " << orders[i].product;
        cout << "\nQuantity: " << orders[i].quantity;
        cout << "\nPayable: " << orders[i].payable << " Rs\n";

        revenue += orders[i].payable;
    }

    cout << "\nTotal Revenue: " << revenue << " Rs\n";
}

int main() {

    displayWelcome();

    int choice;

    do {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Place Order\n";
        cout << "2. View Product Menu\n";
        cout << "3. View Order History\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            placeOrder();
            break;

        case 2:
            showMenu();
            break;

        case 3:
            viewHistory();
            break;

        case 4:
            cout << "Thank you for visiting Butter Cup Bakery!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}
