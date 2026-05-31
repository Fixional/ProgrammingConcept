#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

struct Medicine {
    string name;
    string category;
    double price;
    int stock;

    Medicine(string n, string c, double p, int s)
        : name(n), category(c), price(p), stock(s) {}
};

const int ROWS = 3;
const int COLS = 3;
const int LAYERS = 3;  // 3 layers per category

class PharmacySystem {
private:
    vector<Medicine> allMedicines;
    Medicine* medicines[2][LAYERS][ROWS][COLS] = {};  // 3D array for both pills and syrups
    vector<pair<Medicine*, int>> cart;

    void initializeMedicines() {
        // Initialize all medicines

        // Pill Medicines (Layer 0, 1, 2 - for Pills)
        allMedicines = {
            Medicine("Paracetamol", "pill", 10000, 100),
            Medicine("Amoxicillin", "pill", 15000, 50),
            Medicine("Ibuprofen", "pill", 20000, 30),
            Medicine("Aspirin", "pill", 12000, 70),
            Medicine("Vitamin D", "pill", 25000, 40),
            Medicine("Folic Acid", "pill", 30000, 35),
            Medicine("Antacid", "pill", 8000, 90),
            Medicine("Antihistamine", "pill", 18000, 60),
            Medicine("Probiotic", "pill", 28000, 40),
            Medicine("Doxycycline", "pill", 22000, 40),
            Medicine("Loperamide", "pill", 19000, 50),
            Medicine("Tums", "pill", 15000, 65),
            Medicine("Caffeine", "pill", 18000, 75),
            Medicine("Naproxen", "pill", 27000, 45),
            Medicine("Melatonin", "pill", 32000, 30),
            Medicine("Magnesium", "pill", 19000, 20),
            Medicine("Zinc", "pill", 17000, 55),
            Medicine("Calcium", "pill", 23000, 60),
            Medicine("Loratadine", "pill", 14000, 90),
            Medicine("Cetirizine", "pill", 16000, 80),
            Medicine("Fluoxetine", "pill", 21000, 50),
            Medicine("Clonazepam", "pill", 25000, 30),
            Medicine("Levofloxacin", "pill", 23000, 60),
            Medicine("Metformin", "pill", 21000, 45),
            Medicine("Ciprofloxacin", "pill", 20000, 40),
            Medicine("Sildenafil", "pill", 22000, 50),
            Medicine("Hydrochlorothiazide", "pill", 26000, 35)
        };

        // Syrup Medicines (Layer 0, 1, 2 - for Syrups)
        vector<Medicine> syrups = {
            Medicine("Cough Syrup", "syrup", 25000, 30),
            Medicine("Fever Syrup", "syrup", 20000, 40),
            Medicine("Antihistamine Syrup", "syrup", 22000, 50),
            Medicine("Vitamin C Syrup", "syrup", 18000, 45),
            Medicine("Iron Syrup", "syrup", 24000, 35),
            Medicine("Multivitamin Syrup", "syrup", 28000, 30),
            Medicine("Zinc Syrup", "syrup", 21000, 50),
            Medicine("Omega-3 Syrup", "syrup", 30000, 20),
            Medicine("Mucolytic Syrup", "syrup", 23000, 15),
            Medicine("Laxative Syrup", "syrup", 22000, 25),
            Medicine("Digestion Syrup", "syrup", 25000, 40),
            Medicine("Antacid Syrup", "syrup", 18000, 50),
            Medicine("Cranberry Syrup", "syrup", 17000, 60),
            Medicine("Ginger Syrup", "syrup", 24000, 30),
            Medicine("Lavender Syrup", "syrup", 23000, 20),
            Medicine("Chamomile Syrup", "syrup", 20000, 45),
            Medicine("Peppermint Syrup", "syrup", 19000, 50),
            Medicine("Elderberry Syrup", "syrup", 25000, 55),
            Medicine("Turmeric Syrup", "syrup", 22000, 40),
            Medicine("Honey Syrup", "syrup", 21000, 60),
            Medicine("Ginseng Syrup", "syrup", 28000, 30),
            Medicine("Echinacea Syrup", "syrup", 23000, 50),
            Medicine("Licorice Syrup", "syrup", 27000, 40),
            Medicine("Throat Lozenges Syrup", "syrup", 25000, 45),
            Medicine("Stomach Relief Syrup", "syrup", 24000, 50),
            Medicine("Papaya Syrup", "syrup", 20000, 30)
        };
        
        allMedicines.insert(allMedicines.end(), syrups.begin(), syrups.end());

        // Populate the 3D array with medicines for pills (0) and syrups (1)
        int index = 0;
        for (int category = 0; category < 2; ++category) {  // 0 for pills, 1 for syrups
            for (int layer = 0; layer < LAYERS; ++layer) {
                for (int row = 0; row < ROWS; ++row) {
                    for (int col = 0; col < COLS; ++col) {
                        if (index < static_cast<int>(allMedicines.size())) {
                            if (allMedicines[index].category == (category == 0 ? "pill" : "syrup")) {
                                medicines[category][layer][row][col] = &allMedicines[index++];
                            }
                        }
                    }
                }
            }
        }
    }

    void clearInput() {
        cin.clear(); // Clear error flag
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
    }

    void displayMedicines(int category, int layer) {
        string categoryName = (category == 0) ? "Pills" : "Syrups";
        cout << "\nAvailable Medicines in " << categoryName << " - Layer " << (layer + 1) << ":\n";

        for (int row = 0; row < ROWS; ++row) {
            for (int col = 0; col < COLS; ++col) {
                int medicineNumber = row * COLS + col + 1;
                if (medicines[category][layer][row][col] != nullptr) {
                    cout << setw(3) << left << medicineNumber << ". "
                         << setw(20) << left << medicines[category][layer][row][col]->name;
                } else {
                    cout << setw(25) << " "; // Empty space for alignment
                }
            }
            cout << endl; // Move to the next row after printing all columns
        }
    }

    void processPayment(double total) {
        cout << "\nSelect payment method:\n";
        cout << "1. Debit/Credit Card\n";
        cout << "2. E-Banking\n";
        cout << "Enter selection (1-2): ";

        int paymentChoice;
        cin >> paymentChoice;

        if (cin.fail() || (paymentChoice < 1 || paymentChoice > 2)) {
            cout << "Invalid selection. Please enter 1 or 2.\n";
            clearInput();
            return;
        }

        string paymentMethod = (paymentChoice == 1) ? "Debit/Credit Card" : "E-Banking";
        cout << "You selected " << paymentMethod << ".\n";

        double payment;
        cout << "Enter payment amount: Rp. ";
        cin >> payment;

        if (payment < total) {
            cout << "Insufficient funds. Please enter a valid amount.\n";
        } else {
            double change = payment - total;
            cout << "Payment successful! Your change is Rp. " << fixed << setprecision(2) << change << endl;
            cout << "Thank you for your purchase!\n";
        }
    }

public:
    PharmacySystem() {
        initializeMedicines();
    }

    void run() {
        while (true) {
            cout << "\nSelect search method:\n";
            cout << "1. By name\n";
            cout << "2. By category\n";
            cout << "Enter selection (1-2): ";

            int selection;
            cin >> selection;
            if (cin.fail() || (selection < 1 || selection > 2)) {
                cout << "Invalid selection. Please enter 1 or 2.\n";
                clearInput();
                continue;
            }

            if (selection == 1) {
                cout << "Enter medicine name: ";
                string name;
                cin.ignore();
                getline(cin, name);

                bool found = false;
                for (auto& med : allMedicines) {
                    if (med.name == name) {
                        found = true;
                        if (med.stock > 0) {
                            cout << "\nMedicine found!\n"
                                 << "Name: " << med.name << "\n"
                                 << "Category: " << med.category << "\n"
                                 << "Price: Rp. " << med.price << "\n"
                                 << "Stock: " << med.stock << "\n";

                            cout << "Enter quantity: ";
                            int quantity;
                            cin >> quantity;

                            if (cin.fail() || quantity <= 0 || quantity > med.stock) {
                                cout << "Invalid quantity or insufficient stock!\n";
                                clearInput();
                            } else {
                                cart.push_back({&med, quantity});
                                med.stock -= quantity;
                                cout << "Added to cart successfully!\n";
                            }
                        } else {
                            cout << "Medicine is out of stock!\n";
                        }
                        break;
                    }
                }
                if (!found) {
                    cout << "Medicine not found!\n";
                }
            } else if (selection == 2) {
                cout << "\nSelect category:\n";
                cout << "1. Pills\n";
                cout << "2. Syrups\n";
                cout << "Enter selection (1-2): ";
                int categoryChoice;
                cin >> categoryChoice;

                if (cin.fail() || (categoryChoice < 1 || categoryChoice > 2)) {
                    cout << "Invalid selection. Please enter 1 or 2.\n";
                    clearInput();
                    continue;
                }

                int category = categoryChoice - 1;  // Convert to 0-based index
                cout << "\nSelect layer (1-3): ";
                int layerChoice;
                cin >> layerChoice;

                if (cin.fail() || (layerChoice < 1 || layerChoice > 3)) {
                    cout << "Invalid selection. Please enter a number between 1 and 3.\n";
                    clearInput();
                    continue;
                }

                int layer = layerChoice - 1;  // Convert to 0-based index
                displayMedicines(category, layer);

                cout << "\nEnter medicine number to purchase: ";
                int medicineNumber;
                cin >> medicineNumber;

                if (cin.fail() || medicineNumber < 1 || medicineNumber > ROWS * COLS) {
                    cout << "Invalid medicine number. Please try again.\n";
                    clearInput();
                    continue;
                }

                int index = medicineNumber - 1;
                int row = index / COLS;
                int col = index % COLS;

                Medicine* med = medicines[category][layer][row][col];
                if (med != nullptr) {
                    cout << "\nMedicine selected:\n";
                    cout << "Name: " << med->name << "\n";
                    cout << "Price: Rp. " << med->price << "\n";
                    cout << "Stock: " << med->stock << "\n";

                    cout << "Enter quantity: ";
                    int quantity;
                    cin >> quantity;

                    if (cin.fail() || quantity <= 0 || quantity > med->stock) {
                        cout << "Invalid quantity or insufficient stock!\n";
                        clearInput();
                    } else {
                        cart.push_back({med, quantity});
                        med->stock -= quantity;
                        cout << "Added to cart successfully!\n";
                    }
                } else {
                    cout << "Invalid selection. Please try again.\n";
                }
            }

            cout << "\nAdd another medicine? (1: Yes, 0: No): ";
            int addMore;
            cin >> addMore;
            if (cin.fail() || (addMore != 0 && addMore != 1)) {
                cout << "Invalid selection. Exiting...\n";
                break;
            }
            if (!addMore) {
                double total = 0;
                cout << "\n=== RECEIPT ===\n";
                cout << setw(20) << left << "Medicine"
                     << setw(10) << "Quantity"
                     << setw(12) << "Price"
                     << "Subtotal\n";
                cout << string(50, '-') << endl;

                for (const auto& item : cart) {
                    double subtotal = item.first->price * item.second;
                    total += subtotal;
                    cout << setw(20) << left << item.first->name
                         << setw(10) << item.second
                         << setw(12) << item.first->price
                         << subtotal << endl;
                }

                cout << string(50, '-') << endl;
                cout << setw(42) << right << "Total: Rp. " << fixed << setprecision(2) << total << endl;

                processPayment(total);
                break;
            }
        }
    }
};

int main() {
    PharmacySystem system;
    system.run();
    return 0;
}