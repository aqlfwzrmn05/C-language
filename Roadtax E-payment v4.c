#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <conio.h>  // for getch()

#define MAX_VEHICLES 100

typedef struct {
    char adminID[20];
    char regNumber[20];
    char model[50];
    int engineCC;
    char regDate[15];
    char vehicleType[20]; // Saloon or Motorcycle
    char expiryDate[15];
    double lastPayment;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicleCount = 0;

bool isVehicleRegistered(const char *regNum) {
    for (int i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].regNumber, regNum) == 0) {
            return true;
        }
    }
    return false;
}

int findVehicleIndex(const char *regNum) {
    for (int i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].regNumber, regNum) == 0) {
            return i;
        }
    }
    return -1;
}

void addVehicle() {
    if (vehicleCount >= MAX_VEHICLES) {
        printf("Vehicle storage full.\n");
        return;
    }

    printf("Enter admin ID: ");
    scanf("%s", vehicles[vehicleCount].adminID);

    int typeChoice;
    printf("Enter vehicle type:\n1. Saloon Car\n2. Motorcycle\nChoice: ");
    scanf("%d", &typeChoice);

    if (typeChoice == 1) {
        strcpy(vehicles[vehicleCount].vehicleType, "Saloon Car");
    } else if (typeChoice == 2) {
        strcpy(vehicles[vehicleCount].vehicleType, "Motorcycle");
    } else {
        printf("Invalid vehicle type. Registration aborted.\n");
        return;
    }

    printf("Enter registration number: ");
    scanf("%s", vehicles[vehicleCount].regNumber);

    if (isVehicleRegistered(vehicles[vehicleCount].regNumber)) {
        printf("Vehicle already registered.\n");
        return;
    }

    printf("Enter model: ");
    scanf("%s", vehicles[vehicleCount].model);
    printf("Enter engine capacity (cc): ");
    scanf("%d", &vehicles[vehicleCount].engineCC);
    printf("Enter registration date (YYYY-MM-DD): ");
    scanf("%s", vehicles[vehicleCount].regDate);

    vehicles[vehicleCount].lastPayment = 0.0;
    strcpy(vehicles[vehicleCount].expiryDate, "-");
    vehicleCount++;

    printf("Vehicle registered successfully.\n\n");
}

void updateVehicleByAdminID(const char *adminID) {
    char regNum[20];
    printf("Enter registration number of the vehicle you want to update: ");
    scanf("%s", regNum);

    int index = findVehicleIndex(regNum);

    if (index == -1 || strcmp(vehicles[index].adminID, adminID) != 0) {
        printf("Vehicle not found under this Admin ID.\n");
        return;
    }

    printf("Updating vehicle for Reg No: %s\n", regNum);

    // Update vehicle type
    int typeChoice;
    printf("Enter new vehicle type:\n1. Saloon Car\n2. Motorcycle\nChoice: ");
    scanf("%d", &typeChoice);

    if (typeChoice == 1) {
        strcpy(vehicles[index].vehicleType, "Saloon Car");
    } else if (typeChoice == 2) {
        strcpy(vehicles[index].vehicleType, "Motorcycle");
    } else {
        printf("Invalid vehicle type. Update aborted.\n");
        return;
    }

    // Update registration number
    printf("Enter new registration number: ");
    scanf("%s", vehicles[index].regNumber);

    // Update model
    printf("Enter new model: ");
    scanf("%s", vehicles[index].model);

    // Update engine capacity
    printf("Enter new engine capacity (cc): ");
    scanf("%d", &vehicles[index].engineCC);

    // Update registration date
    printf("Enter new registration date (YYYY-MM-DD): ");
    scanf("%s", vehicles[index].regDate);

    printf("Vehicle updated successfully.\n");
}

void deleteVehicle() {
    char regNum[20];
    printf("Enter registration number to delete: ");
    scanf("%s", regNum);
    int index = findVehicleIndex(regNum);

    if (index == -1) {
        printf("Vehicle not found.\n");
        return;
    }

    for (int i = index; i < vehicleCount - 1; i++) {
        vehicles[i] = vehicles[i + 1];
    }
    vehicleCount--;

    printf("Vehicle deleted successfully.\n");
}

void viewVehicleRegistration() {
    if (vehicleCount == 0) {
        printf("No vehicles registered yet.\n");
        return;
    }
    printf("#################################################################################\n");
    printf("# __   __   _    _    _       ___          _    _            _   _              #\n");
    printf("# ` ` / /__| |_ (_)__| |___  | _ `___ __ _(_)__| |_ _ _ __ _| |_(_)___ _ _  ___ #\n");
    printf("#  ` V / -_) ' `| / _| / -_) |   / -_) _` | (_-<  _| '_/ _` |  _| / _ ` ' `(_-< #\n");
    printf("#   `_/`___|_||_|_`__|_`___| |_|_`___`__, |_/__/`__|_| `__,_|`__|_`___/_||_/__/ #\n");
    printf("#                                    |___/                                      #\n");
    printf("#################################################################################\n");
    for (int i = 0; i < vehicleCount; i++) {
        printf("Admin ID: %s  |  Type: %s  |  Reg No: %s  |  Model: %s  |  CC: %d  |  Reg Date: %s\n",
               vehicles[i].adminID,
               vehicles[i].vehicleType,
               vehicles[i].regNumber,
               vehicles[i].model,
               vehicles[i].engineCC,
               vehicles[i].regDate);
    }

    int choice;
    printf("\n1. Update Vehicle\n2. Delete Vehicle\n3. Back to Menu\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) {
    char adminID[20];
    printf("Enter your Admin ID: ");
    scanf("%s", adminID);
    updateVehicleByAdminID(adminID);
    }

    else if (choice == 2) deleteVehicle();
}

void paymentSection(double total, int index) {
    double payment;
    printf("Enter payment amount: RM");
    scanf("%lf", &payment);

    if (payment < total) {
        printf("Insufficient payment. You still owe RM%.2lf\n", total - payment);
    } else {
        printf("Payment accepted. Your change is RM%.2lf\n", payment - total);
        vehicles[index].lastPayment = total;
        strcpy(vehicles[index].expiryDate, "2026-12-31");
    }
}

void calculateSaloon(int cc, int region, int index) {
    double baseRate = 0, progressiveRate = 0, total = 0;
    if (region == 1) {
        printf("+---------------------------+------------+----------------------+----------------------+\n");
        printf("|                           Saloon Car (Peninsular Malaysia)                           |\n");
        printf("+---------------------------+------------+----------------------+----------------------+\n");
        printf("|     Engine Capacity       | Base Rate  |  Progressive Rate    |    Total Road Tax    |\n");
        printf("|          (CC)             |    (RM)    |     (RM per CC)      |         (RM)         |\n");
        printf("+---------------------------+------------+----------------------+----------------------+\n");
        printf("| 1,000 and below           |    20.00   |         -            |       20.00          |\n");
        printf("| 1,001 to 1,200            |    55.00   |         -            |       55.00          |\n");
        printf("| 1,201 to 1,400            |    70.00   |         -            |       70.00          |\n");
        printf("| 1,401 to 1,600            |    90.00   |         -            |       90.00          |\n");
        printf("| 1,601 to 1,800            |   200.00   |        0.40          |   200.40 to 280.00   |\n");
        printf("| 1,801 to 2,000            |   280.00   |        0.50          |   280.50 to 380.00   |\n");
        printf("| 2,001 to 2,500            |   380.00   |        1.00          |   381.00 to 880.00   |\n");
        printf("| 2,501 to 3,000            |   880.00   |        2.50          |  882.50 to 2,130.00  |\n");
        printf("| 3,001 and above           |  2,130.00  |        4.50          |  2,134.50 and above  |\n");
        printf("+---------------------------+------------+----------------------+----------------------+\n\n");
        if (cc <= 1000) total = 20.00;
        else if (cc <= 1200) total = 55.00;
        else if (cc <= 1400) total = 70.00;
        else if (cc <= 1600) total = 90.00;
        else if (cc <= 1800) { baseRate = 200.00; progressiveRate = 0.40; total = baseRate + (cc - 1600) * progressiveRate; }
        else if (cc <= 2000) { baseRate = 280.00; progressiveRate = 0.50; total = baseRate + (cc - 1800) * progressiveRate; }
        else if (cc <= 2500) { baseRate = 380.00; progressiveRate = 1.00; total = baseRate + (cc - 2000) * progressiveRate; }
        else if (cc <= 3000) { baseRate = 880.00; progressiveRate = 2.50; total = baseRate + (cc - 2500) * progressiveRate; }
        else { baseRate = 2130.00; progressiveRate = 4.50; total = baseRate + (cc - 3000) * progressiveRate; }
    } else {
        printf("+---------------------------+------------+----------------------+----------------------+\n");
        printf("|                             Saloon Car (Sabah & Sarawak)                             |\n");
        printf("+---------------------------+------------+----------------------+----------------------+\n");
        printf("|     Engine Capacity       | Base Rate  |  Progressive Rate    |    Total Road Tax    |\n");
        printf("|          (CC)             |    (RM)    |     (RM per CC)      |         (RM)         |\n");
        printf("+---------------------------+------------+----------------------+----------------------+\n");
        printf("| 1,000 and below           |   20.00    |         -            |      20.00           |\n");
        printf("| 1,001 to 1,200            |   44.00    |         -            |      44.00           |\n");
        printf("| 1,201 to 1,400            |   56.00    |         -            |      56.00           |\n");
        printf("| 1,401 to 1,600            |   72.00    |         -            |      72.00           |\n");
        printf("| 1,601 to 1,800            |   160.00   |        0.32          |    160.32 to 224.00  |\n");
        printf("| 1,801 to 2,000            |   224.00   |        0.25          |    224.25 to 274.00  |\n");
        printf("| 2,001 to 2,500            |   274.00   |        0.50          |    274.50 to 524.00  |\n");
        printf("| 2,501 to 3,000            |   524.00   |        1.00          |  525.00 to 1,024.00  |\n");
        printf("| 3,001 and above           |   1,024.00 |        1.35          |  1,025.35 and above  |\n");
        printf("+---------------------------+------------+----------------------+----------------------+\n\n");
        if (cc <= 1000) total = 20.00;
        else if (cc <= 1200) total = 44.00;
        else if (cc <= 1400) total = 56.00;
        else if (cc <= 1600) total = 72.00;
        else if (cc <= 1800) { baseRate = 160.00; progressiveRate = 0.32; total = baseRate + (cc - 1600) * progressiveRate; }
        else if (cc <= 2000) { baseRate = 224.00; progressiveRate = 0.25; total = baseRate + (cc - 1800) * progressiveRate; }
        else if (cc <= 2500) { baseRate = 274.00; progressiveRate = 0.50; total = baseRate + (cc - 2000) * progressiveRate; }
        else if (cc <= 3000) { baseRate = 524.00; progressiveRate = 1.00; total = baseRate + (cc - 2500) * progressiveRate; }
        else { baseRate = 1024.00; progressiveRate = 1.35; total = baseRate + (cc - 3000) * progressiveRate; }
    }

    printf("Total Road Tax (Saloon - %s): RM%.2lf\n", (region == 1 ? "Peninsular" : "Sabah/Sarawak"), total);
    paymentSection(total, index);
}

void calculateMotorcycle(int cc, int region, int index) {
    printf("\n");
    printf("+------------------------+--------------------+----------------------------+\n");
    printf("|  Engine Capacity (CC)  | Peninsular Malaysia|       Sabah & Sarawak      |\n");
    printf("+------------------------+--------------------+----------------------------+\n");
    printf("|     150 and below      |        RM2         |            RM2             |\n");
    printf("|     151 to 200         |        RM30        |            RM9             |\n");
    printf("|     201 to 250         |        RM50        |            RM12            |\n");
    printf("|     251 to 500         |        RM180       |            RM30            |\n");
    printf("|     501 to 800         |        RM250       |            RM40            |\n");
    printf("|     801 and above      |        RM350       |            RM42            |\n");
    printf("+------------------------+--------------------+----------------------------+\n\n");
    double total = 0;
    if (cc <= 150) total = 2.00;
    else if (cc <= 200) total = (region == 1) ? 30.00 : 9.00;
    else if (cc <= 250) total = (region == 1) ? 50.00 : 12.00;
    else if (cc <= 500) total = (region == 1) ? 180.00 : 30.00;
    else if (cc <= 800) total = (region == 1) ? 250.00 : 40.00;
    else total = (region == 1) ? 350.00 : 42.00;

    printf("Total Road Tax (Motorcycle - %s): RM%.2lf\n", (region == 1 ? "Peninsular" : "Sabah/Sarawak"), total);
    paymentSection(total, index);
}

void displayPaymentHistoryByAdmin() {
    if (vehicleCount == 0) {
        printf("No payment records found.\n");
        return;
    }

    char adminID[20];
    printf("Enter your Admin ID to view your payment history: ");
    scanf("%s", adminID);

    bool exists = false;
    for (int i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].adminID, adminID) == 0) {
            exists = true;
            break;
        }
    }

    if (!exists) {
        printf("Admin ID doesn't exist. Please register a vehicle first.\n");
        return;
    }

    printf("0~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~0\n");
    printf("0  ___              _ _              ___                         _     _  _ _    _                 0\n");
    printf("0 | _ `___  __ _ __| | |_ __ ___ __ | _ `__ _ _  _ _ __  ___ _ _| |_  | || (_)__| |_ ___ _ _ _  _  0\n");
    printf("0 |   / _ `/ _` / _` |  _/ _` ` ` / |  _/ _` | || | '  `/ -_) ' `  _| | __ | (_-<  _/ _ ` '_| || | 0\n");
    printf("0 |_|_`___/`__,_`__,_|`__`__,_/_`_/ |_| `__,_|`_, |_|_|_`___|_||_`__| |_||_|_/__/`__`___/_|  `_, | 0\n");
    printf("0                                             |__/                                           |__/  0\n");
    printf("0~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~0\n");
    printf("Admin ID: %s \n\n", adminID);

    for (int i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].adminID, adminID) == 0) {
            // Calculate expiryDate = regDate + 1 year
            char expDate[15];
            int year, month, day;
            sscanf(vehicles[i].regDate, "%d-%d-%d", &year, &month, &day);
            year += 1;
            sprintf(expDate, "%04d-%02d-%02d", year, month, day);
            strcpy(vehicles[i].expiryDate, expDate);

            printf("Reg No: %s  |  Model: %s  |  Type: %s  |  Last Paid: RM%.2lf  |  Expiry: %s\n",
                   vehicles[i].regNumber,
                   vehicles[i].model,
                   vehicles[i].vehicleType,
                   vehicles[i].lastPayment,
                   vehicles[i].expiryDate);
        }
    }

    char key;
    do {
        printf("\nPress '1' to return to the main menu: ");
        key = getch();
        if (key != '1') {
            printf("\nInvalid input. Please press '1'.\n");
        }
    } while (key != '1');
}

bool isAdminIDExists(const char *adminID) {
    for (int i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].adminID, adminID) == 0) {
            return true;
        }
    }
    return false;
}

void viewUpdateDeleteByAdminID() {
    if (vehicleCount == 0) {
        printf("No vehicle records found.\n");
        return;
    }

    char inputAdminID[20];
    printf("Enter your Admin ID to view / update / delete your vehicle: ");
    scanf("%s", inputAdminID);

    if (!isAdminIDExists(inputAdminID)) {
        printf("Admin ID doesn't exist. Please register a vehicle first.\n");
        return;
    }
    printf("#################################################################################\n");
    printf("# __   __   _    _    _       ___          _    _            _   _              #\n");
    printf("# ` ` / /__| |_ (_)__| |___  | _ `___ __ _(_)__| |_ _ _ __ _| |_(_)___ _ _  ___ #\n");
    printf("#  ` V / -_) ' `| / _| / -_) |   / -_) _` | (_-<  _| '_/ _` |  _| / _ ` ' `(_-< #\n");
    printf("#   `_/`___|_||_|_`__|_`___| |_|_`___`__, |_/__/`__|_| `__,_|`__|_`___/_||_/__/ #\n");
    printf("#                                    |___/                                      #\n");
    printf("#################################################################################\n");
    printf("Admin ID: %s \n\n", inputAdminID);
    for (int i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i].adminID, inputAdminID) == 0) {
            printf("Type: %s  |  Reg No: %s  |  Model: %s  |  CC: %d  |  Reg Date: %s\n",
                   vehicles[i].vehicleType,
                   vehicles[i].regNumber,
                   vehicles[i].model,
                   vehicles[i].engineCC,
                   vehicles[i].regDate);
        }
    }

    int action;
    printf("\n1. Update Vehicle\n2. Delete Vehicle\n3. Back to Menu\nChoice: ");
    scanf("%d", &action);

    if (action == 1) updateVehicleByAdminID(inputAdminID);
    else if (action == 2) deleteVehicle();
}

void saveToFile() {
    FILE *fp = fopen("vehicles.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < vehicleCount; i++) {
        fprintf(fp, "%s,%s,%s,%d,%s,%s,%s,%.2lf\n",
                vehicles[i].adminID,
                vehicles[i].regNumber,
                vehicles[i].model,
                vehicles[i].engineCC,
                vehicles[i].regDate,
                vehicles[i].vehicleType,
                vehicles[i].expiryDate,
                vehicles[i].lastPayment);
    }

    fclose(fp);
    printf("Data saved to vehicles.txt\n");
}

void loadFromFile() {
    FILE *fp = fopen("vehicles.txt", "r");
    if (fp == NULL) return; // first run, no file

    while (fscanf(fp, "%[^,],%[^,],%[^,],%d,%[^,],%[^,],%[^,],%lf\n",
                  vehicles[vehicleCount].adminID,
                  vehicles[vehicleCount].regNumber,
                  vehicles[vehicleCount].model,
                  &vehicles[vehicleCount].engineCC,
                  vehicles[vehicleCount].regDate,
                  vehicles[vehicleCount].vehicleType,
                  vehicles[vehicleCount].expiryDate,
                  &vehicles[vehicleCount].lastPayment) == 8) {
        vehicleCount++;
    }

    fclose(fp);
    printf("Data loaded from vehicles.txt\n");
}

int main() {
    // Load data from file at the beginning
    loadFromFile();

    int choice;
    while (1) {
        printf("\n++=====================================================================================================++\n");
        printf("||     ____                  ____                ______     ____                                   __  ||\n");
        printf("||    / __ `____  ____ _____/ / /_____ __  __   / ____/    / __ `____ ___  ______ ___  ___  ____  / /_ ||\n");
        printf("||   / /_/ / __ `/ __ `/ __  / __/ __ `/ |/_/  / __/______/ /_/ / __ `/ / / / __ `__ `/ _ `/ __ `/ __/ ||\n");
        printf("||  / _, _/ /_/ / /_/ / /_/ / /_/ /_/ />  <   / /__/_____/ ____/ /_/ / /_/ / / / / / /  __/ / / / /_   ||\n");
        printf("|| /_/ |_|`____/`__,_/`__,_/`__/`__,_/_/|_|  /_____/    /_/    `__,_/___, /_/ /_/ /_/`___/_/ /_/`__/   ||\n");
        printf("||                                                                  `____/                             ||\n");
        printf("++-----------------------------------------------------------------------------------------------------++\n");
        printf("||                                      1. Register New Vehicle                                        ||\n");
        printf("||                                      2. View / Update / Delete Vehicle                              ||\n");
        printf("||                                      3. Make Roadtax Payment                                        ||\n");
        printf("||                                      4. View Payment History                                        ||\n");
        printf("||                                      5. Exit                                                        ||\n");
        printf("++=====================================================================================================++\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addVehicle();
                break;

            case 2:
                viewUpdateDeleteByAdminID();
                break;

            case 3: {
                char regNum[20];
                printf("Enter vehicle registration number: ");
                scanf("%s", regNum);
                int index = findVehicleIndex(regNum);

                if (index == -1) {
                    printf("Vehicle not found. Please register first.\n");
                    break;
                }

                int region;
                printf("Select region:\n 1. Peninsular Malaysia\n 2. Sabah & Sarawak\nChoice: ");
                scanf("%d", &region);

                if (region != 1 && region != 2) {
                    printf("Invalid region selection.\n");
                    break;
                }

                if (strcmp(vehicles[index].vehicleType, "Saloon Car") == 0) {
                    calculateSaloon(vehicles[index].engineCC, region, index);
                } else if (strcmp(vehicles[index].vehicleType, "Motorcycle") == 0) {
                    calculateMotorcycle(vehicles[index].engineCC, region, index);
                } else {
                    printf("Unknown vehicle type. Payment aborted.\n");
                }
                break;
            }

            case 4:
                displayPaymentHistoryByAdmin();
                break;

            case 5:
                // Save data to file before exit
                saveToFile();
                printf("Exiting system. Thank you for visiting and have a nice day :D\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
