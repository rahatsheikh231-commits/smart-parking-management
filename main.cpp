#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <limits>

using namespace std;

struct Vehicle
{
    string number;
    string owner;
    string phone;
    string type;
    string slot;
    string entryTime;
    string exitTime;

    double parkingHours = 0;
    double chargingHours = 0;
    double totalFee = 0;

    bool charging = false;
    bool parked = true;
};


// Parking slots
const int NORMAL_COUNT = 8;
const int VIP_COUNT = 3;
const int EV_COUNT = 4;

string normalSlots[NORMAL_COUNT] =
{
    "N1", "N2", "N3", "N4",
    "N5", "N6", "N7", "N8"
};

string vipSlots[VIP_COUNT] =
{
    "V1", "V2", "V3"
};

string evSlots[EV_COUNT] =
{
    "E1", "E2", "E3", "E4"
};


// Parking rates
const double NORMAL_RATE = 30.0;
const double VIP_RATE = 50.0;
const double EV_RATE = 40.0;
const double CHARGING_RATE = 15.0;


// Get current date and time
string getCurrentTime()
{
    time_t currentTime = time(nullptr);

    tm* localTime = localtime(&currentTime);

    char buffer[30];

    strftime(
        buffer,
        sizeof(buffer),
        "%Y-%m-%d %H:%M:%S",
        localTime
    );

    return string(buffer);
}


// Save parking records
void saveData(const vector<Vehicle>& vehicles)
{
    ofstream file("parking_data.txt");

    for (const auto& vehicle : vehicles)
    {
        file
            << vehicle.number << "|"
            << vehicle.owner << "|"
            << vehicle.phone << "|"
            << vehicle.type << "|"
            << vehicle.slot << "|"
            << vehicle.entryTime << "|"
            << vehicle.exitTime << "|"
            << vehicle.parkingHours << "|"
            << vehicle.chargingHours << "|"
            << vehicle.totalFee << "|"
            << vehicle.charging << "|"
            << vehicle.parked
            << "\n";
    }

    file.close();
}


// Load previous records
void loadData(vector<Vehicle>& vehicles)
{
    ifstream file("parking_data.txt");

    if (!file)
    {
        return;
    }

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        Vehicle vehicle;
        string temp;

        getline(ss, vehicle.number, '|');
        getline(ss, vehicle.owner, '|');
        getline(ss, vehicle.phone, '|');
        getline(ss, vehicle.type, '|');
        getline(ss, vehicle.slot, '|');
        getline(ss, vehicle.entryTime, '|');
        getline(ss, vehicle.exitTime, '|');

        getline(ss, temp, '|');
        vehicle.parkingHours = stod(temp);

        getline(ss, temp, '|');
        vehicle.chargingHours = stod(temp);

        getline(ss, temp, '|');
        vehicle.totalFee = stod(temp);

        getline(ss, temp, '|');
        vehicle.charging = (temp == "1");

        getline(ss, temp, '|');
        vehicle.parked = (temp == "1");

        vehicles.push_back(vehicle);
    }

    file.close();
}


// Check whether a slot is occupied
bool isSlotOccupied(
    const vector<Vehicle>& vehicles,
    const string& slot
)
{
    for (const auto& vehicle : vehicles)
    {
        if (
            vehicle.parked &&
            vehicle.slot == slot
        )
        {
            return true;
        }
    }

    return false;
}


// Show all parking slots
void showParkingSlots(
    const vector<Vehicle>& vehicles
)
{
    cout << "\n";
    cout << "============================================\n";
    cout << "             PARKING SLOT STATUS\n";
    cout << "============================================\n";

    cout << "\nNormal Parking:\n";

    for (const auto& slot : normalSlots)
    {
        cout << slot
             << "["
             << (isSlotOccupied(vehicles, slot)
                 ? "Occupied"
                 : "Available")
             << "]  ";
    }

    cout << "\n\nVIP Parking:\n";

    for (const auto& slot : vipSlots)
    {
        cout << slot
             << "["
             << (isSlotOccupied(vehicles, slot)
                 ? "Occupied"
                 : "Available")
             << "]  ";
    }

    cout << "\n\nEV Parking:\n";

    for (const auto& slot : evSlots)
    {
        cout << slot
             << "["
             << (isSlotOccupied(vehicles, slot)
                 ? "Occupied"
                 : "Available")
             << "]  ";
    }

    cout << "\n";
    cout << "============================================\n";
}


// Find available slots
vector<string> getAvailableSlots(
    const vector<Vehicle>& vehicles,
    const string& type
)
{
    vector<string> available;

    if (type == "Normal")
    {
        for (const auto& slot : normalSlots)
        {
            if (!isSlotOccupied(vehicles, slot))
            {
                available.push_back(slot);
            }
        }
    }
    else if (type == "VIP")
    {
        for (const auto& slot : vipSlots)
        {
            if (!isSlotOccupied(vehicles, slot))
            {
                available.push_back(slot);
            }
        }
    }
    else if (type == "EV")
    {
        for (const auto& slot : evSlots)
        {
            if (!isSlotOccupied(vehicles, slot))
            {
                available.push_back(slot);
            }
        }
    }

    return available;
}


// Check whether vehicle is already parked
bool alreadyParked(
    const vector<Vehicle>& vehicles,
    const string& number
)
{
    for (const auto& vehicle : vehicles)
    {
        if (
            vehicle.parked &&
            vehicle.number == number
        )
        {
            return true;
        }
    }

    return false;
}


// Register and park vehicle
void registerVehicle(
    vector<Vehicle>& vehicles
)
{
    Vehicle vehicle;

    cout << "\n";
    cout << "============================================\n";
    cout << "             VEHICLE REGISTRATION\n";
    cout << "============================================\n";

    cout << "Vehicle Number: ";
    cin >> vehicle.number;

    if (alreadyParked(
            vehicles,
            vehicle.number
        ))
    {
        cout << "\nThis vehicle is already parked.\n";
        return;
    }

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );

    cout << "Owner Name: ";
    getline(cin, vehicle.owner);

    cout << "Phone Number: ";
    getline(cin, vehicle.phone);


    cout << "\nSelect Parking Type\n";

    cout << "1. Normal Parking - 30 Tk/hour\n";
    cout << "2. VIP Parking    - 50 Tk/hour\n";
    cout << "3. EV Parking     - 40 Tk/hour\n";

    cout << "Enter Choice: ";

    int choice;
    cin >> choice;


    if (choice == 1)
    {
        vehicle.type = "Normal";
    }
    else if (choice == 2)
    {
        vehicle.type = "VIP";
    }
    else if (choice == 3)
    {
        vehicle.type = "EV";
    }
    else
    {
        cout << "\nInvalid parking type.\n";
        return;
    }


    // EV charging option
    if (vehicle.type == "EV")
    {
        char answer;

        cout << "\nDo you need EV charging? (Y/N): ";
        cin >> answer;

        if (
            answer == 'Y' ||
            answer == 'y'
        )
        {
            vehicle.charging = true;
        }
        else
        {
            vehicle.charging = false;
        }
    }


    // Check available slot
    vector<string> availableSlots =
        getAvailableSlots(
            vehicles,
            vehicle.type
        );


    if (availableSlots.empty())
    {
        cout << "\n";
        cout << "No "
             << vehicle.type
             << " parking slot is available.\n";

        return;
    }


    showParkingSlots(vehicles);


    cout << "\nAvailable "
         << vehicle.type
         << " Slots:\n";


    for (
        size_t i = 0;
        i < availableSlots.size();
        i++
    )
    {
        cout
            << i + 1
            << ". "
            << availableSlots[i]
            << "\n";
    }


    cout << "\nSelect Slot: ";

    int slotChoice;
    cin >> slotChoice;


    if (
        slotChoice < 1 ||
        slotChoice > (int)availableSlots.size()
    )
    {
        cout << "\nInvalid slot selection.\n";
        return;
    }


    vehicle.slot =
        availableSlots[slotChoice - 1];

    vehicle.entryTime =
        getCurrentTime();

    vehicle.parked = true;


    vehicles.push_back(vehicle);

    saveData(vehicles);


    cout << "\n";
    cout << "============================================\n";
    cout << "            PARKING CONFIRMED\n";
    cout << "============================================\n";

    cout << "Vehicle Number : "
         << vehicle.number
         << "\n";

    cout << "Owner Name     : "
         << vehicle.owner
         << "\n";

    cout << "Parking Type   : "
         << vehicle.type
         << "\n";

    cout << "Parking Slot   : "
         << vehicle.slot
         << "\n";

    cout << "EV Charging    : "
         << (vehicle.charging
             ? "Yes"
             : "No")
         << "\n";

    cout << "Entry Time     : "
         << vehicle.entryTime
         << "\n";

    cout << "============================================\n";

    cout << "\nVehicle parked successfully!\n";
}


// Find active vehicle
Vehicle* findVehicle(
    vector<Vehicle>& vehicles,
    const string& number
)
{
    for (auto& vehicle : vehicles)
    {
        if (
            vehicle.parked &&
            vehicle.number == number
        )
        {
            return &vehicle;
        }
    }

    return nullptr;
}


// Vehicle exit and fee calculation
void vehicleExit(
    vector<Vehicle>& vehicles
)
{
    string number;

    cout << "\n";
    cout << "============================================\n";
    cout << "                 VEHICLE EXIT\n";
    cout << "============================================\n";

    cout << "Vehicle Number: ";
    cin >> number;


    Vehicle* vehicle =
        findVehicle(
            vehicles,
            number
        );


    if (vehicle == nullptr)
    {
        cout << "\nNo active parking record found.\n";
        return;
    }


    cout << "\nVehicle Information\n";

    cout << "--------------------------------------------\n";

    cout << "Vehicle : "
         << vehicle->number
         << "\n";

    cout << "Owner   : "
         << vehicle->owner
         << "\n";

    cout << "Type    : "
         << vehicle->type
         << "\n";

    cout << "Slot    : "
         << vehicle->slot
         << "\n";

    cout << "Entry   : "
         << vehicle->entryTime
         << "\n";


    cout << "\nEnter Parking Duration (hours): ";

    cin >> vehicle->parkingHours;


    if (vehicle->parkingHours <= 0)
    {
        cout << "\nInvalid parking duration.\n";
        return;
    }


    double parkingFee = 0;


    if (vehicle->type == "Normal")
    {
        parkingFee =
            vehicle->parkingHours
            * NORMAL_RATE;
    }
    else if (vehicle->type == "VIP")
    {
        parkingFee =
            vehicle->parkingHours
            * VIP_RATE;
    }
    else
    {
        parkingFee =
            vehicle->parkingHours
            * EV_RATE;
    }


    double chargingFee = 0;


    if (vehicle->charging)
    {
        cout << "\nEV Charging Duration (hours): ";

        cin >> vehicle->chargingHours;


        if (vehicle->chargingHours < 0)
        {
            cout << "\nInvalid charging duration.\n";
            return;
        }


        chargingFee =
            vehicle->chargingHours
            * CHARGING_RATE;
    }


    vehicle->totalFee =
        parkingFee + chargingFee;


    vehicle->exitTime =
        getCurrentTime();

    vehicle->parked = false;


    saveData(vehicles);


    cout << fixed
         << setprecision(2);


    cout << "\n";
    cout << "============================================\n";
    cout << "              PARKING RECEIPT\n";
    cout << "============================================\n";

    cout << "Vehicle Number : "
         << vehicle->number
         << "\n";

    cout << "Parking Type   : "
         << vehicle->type
         << "\n";

    cout << "Parking Slot   : "
         << vehicle->slot
         << "\n";

    cout << "Parking Hours  : "
         << vehicle->parkingHours
         << "\n";

    cout << "Parking Fee    : "
         << parkingFee
         << " Tk\n";


    if (vehicle->charging)
    {
        cout << "Charging Hours : "
             << vehicle->chargingHours
             << "\n";

        cout << "Charging Fee   : "
             << chargingFee
             << " Tk\n";
    }


    cout << "--------------------------------------------\n";

    cout << "TOTAL FEE      : "
         << vehicle->totalFee
         << " Tk\n";

    cout << "Exit Time      : "
         << vehicle->exitTime
         << "\n";

    cout << "============================================\n";
}


// Search vehicle
void searchVehicle(
    const vector<Vehicle>& vehicles
)
{
    string number;

    cout << "\nEnter Vehicle Number: ";
    cin >> number;


    bool found = false;


    for (const auto& vehicle : vehicles)
    {
        if (vehicle.number == number)
        {
            found = true;

            cout << "\n";
            cout << "============================================\n";
            cout << "               VEHICLE RECORD\n";
            cout << "============================================\n";

            cout << "Vehicle Number : "
                 << vehicle.number
                 << "\n";

            cout << "Owner Name     : "
                 << vehicle.owner
                 << "\n";

            cout << "Phone Number   : "
                 << vehicle.phone
                 << "\n";

            cout << "Parking Type   : "
                 << vehicle.type
                 << "\n";

            cout << "Parking Slot   : "
                 << vehicle.slot
                 << "\n";

            cout << "Entry Time     : "
                 << vehicle.entryTime
                 << "\n";

            cout << "Status         : "
                 << (
                     vehicle.parked
                     ? "Currently Parked"
                     : "Exited"
                 )
                 << "\n";


            if (!vehicle.parked)
            {
                cout << "Exit Time      : "
                     << vehicle.exitTime
                     << "\n";

                cout << "Total Fee      : "
                     << fixed
                     << setprecision(2)
                     << vehicle.totalFee
                     << " Tk\n";
            }

            cout << "============================================\n";
        }
    }


    if (!found)
    {
        cout << "\nNo record found.\n";
    }
}


// Show current parked vehicles
void showCurrentVehicles(
    const vector<Vehicle>& vehicles
)
{
    cout << "\n";
    cout << "============================================\n";
    cout << "             CURRENT PARKING\n";
    cout << "============================================\n";


    bool found = false;


    for (const auto& vehicle : vehicles)
    {
        if (vehicle.parked)
        {
            found = true;

            cout << "\nVehicle Number : "
                 << vehicle.number
                 << "\n";

            cout << "Owner Name     : "
                 << vehicle.owner
                 << "\n";

            cout << "Parking Type   : "
                 << vehicle.type
                 << "\n";

            cout << "Slot           : "
                 << vehicle.slot
                 << "\n";

            cout << "Entry Time     : "
                 << vehicle.entryTime
                 << "\n";

            cout << "--------------------------------------------\n";
        }
    }


    if (!found)
    {
        cout << "\nNo vehicle is currently parked.\n";
    }
}


// Show all records
void showAllRecords(
    const vector<Vehicle>& vehicles
)
{
    cout << "\n";
    cout << "============================================\n";
    cout << "             PARKING RECORDS\n";
    cout << "============================================\n";


    if (vehicles.empty())
    {
        cout << "\nNo records available.\n";
        return;
    }


    for (
        size_t i = 0;
        i < vehicles.size();
        i++
    )
    {
        const auto& vehicle =
            vehicles[i];


        cout << "\nRecord "
             << i + 1
             << "\n";

        cout << "--------------------------------------------\n";

        cout << "Vehicle : "
             << vehicle.number
             << "\n";

        cout << "Owner   : "
             << vehicle.owner
             << "\n";

        cout << "Type    : "
             << vehicle.type
             << "\n";

        cout << "Slot    : "
             << vehicle.slot
             << "\n";

        cout << "Status  : "
             << (
                 vehicle.parked
                 ? "Parked"
                 : "Exited"
             )
             << "\n";


        if (!vehicle.parked)
        {
            cout << "Fee     : "
                 << fixed
                 << setprecision(2)
                 << vehicle.totalFee
                 << " Tk\n";
        }
    }
}


// Admin dashboard
void adminDashboard(
    const vector<Vehicle>& vehicles
)
{
    int normalOccupied = 0;
    int vipOccupied = 0;
    int evOccupied = 0;

    double totalRevenue = 0;


    for (const auto& vehicle : vehicles)
    {
        if (vehicle.parked)
        {
            if (vehicle.type == "Normal")
                normalOccupied++;

            else if (vehicle.type == "VIP")
                vipOccupied++;

            else if (vehicle.type == "EV")
                evOccupied++;
        }
        else
        {
            totalRevenue +=
                vehicle.totalFee;
        }
    }


    cout << "\n";
    cout << "============================================\n";
    cout << "              ADMIN DASHBOARD\n";
    cout << "============================================\n";


    cout << "\nNormal Parking\n";
    cout << "Total     : "
         << NORMAL_COUNT
         << "\n";

    cout << "Occupied  : "
         << normalOccupied
         << "\n";

    cout << "Available : "
         << NORMAL_COUNT - normalOccupied
         << "\n";


    cout << "\nVIP Parking\n";
    cout << "Total     : "
         << VIP_COUNT
         << "\n";

    cout << "Occupied  : "
         << vipOccupied
         << "\n";

    cout << "Available : "
         << VIP_COUNT - vipOccupied
         << "\n";


    cout << "\nEV Parking\n";
    cout << "Total     : "
         << EV_COUNT
         << "\n";

    cout << "Occupied  : "
         << evOccupied
         << "\n";

    cout << "Available : "
         << EV_COUNT - evOccupied
         << "\n";


    cout << "\nTotal Revenue: "
         << fixed
         << setprecision(2)
         << totalRevenue
         << " Tk\n";


    cout << "\n";
    cout << "1. Show All Records\n";
    cout << "2. Show Current Vehicles\n";
    cout << "3. Search Vehicle\n";
    cout << "4. Back\n";

    cout << "Enter Choice: ";

    int choice;
    cin >> choice;


    if (choice == 1)
    {
        showAllRecords(vehicles);
    }
    else if (choice == 2)
    {
        showCurrentVehicles(vehicles);
    }
    else if (choice == 3)
    {
        searchVehicle(vehicles);
    }
}


// Admin login
bool adminLogin()
{
    string username;
    string password;


    cout << "\n";
    cout << "============================================\n";
    cout << "                ADMIN LOGIN\n";
    cout << "============================================\n";


    cout << "Username: ";
    cin >> username;


    cout << "Password: ";
    cin >> password;


    if (
        username == "admin" &&
        password == "1234"
    )
    {
        cout << "\nLogin successful!\n";

        return true;
    }


    cout << "\nIncorrect username or password.\n";

    return false;
}


// User menu
void userMenu(
    vector<Vehicle>& vehicles
)
{
    while (true)
    {
        cout << "\n";
        cout << "============================================\n";
        cout << "                 USER MENU\n";
        cout << "============================================\n";

        cout << "1. Register & Park Vehicle\n";
        cout << "2. Vehicle Exit & Fee\n";
        cout << "3. Show Parking Slots\n";
        cout << "4. Search Vehicle\n";
        cout << "5. Back\n";

        cout << "Enter Choice: ";


        int choice;
        cin >> choice;


        if (choice == 1)
        {
            registerVehicle(vehicles);
        }
        else if (choice == 2)
        {
            vehicleExit(vehicles);
        }
        else if (choice == 3)
        {
            showParkingSlots(vehicles);
        }
        else if (choice == 4)
        {
            searchVehicle(vehicles);
        }
        else if (choice == 5)
        {
            return;
        }
        else
        {
            cout << "\nInvalid choice.\n";
        }
    }
}


// Main function
int main()
{
    vector<Vehicle> vehicles;


    loadData(vehicles);


    while (true)
    {
        cout << "\n\n";

        cout << "================================================\n";
        cout << "       SMART PARKING MANAGEMENT SYSTEM\n";
        cout << "================================================\n";

        cout << "1. User\n";
        cout << "2. Admin\n";
        cout << "3. Show Parking Slots\n";
        cout << "4. Exit\n";

        cout << "================================================\n";

        cout << "Enter Choice: ";


        int choice;
        cin >> choice;


        if (choice == 1)
        {
            userMenu(vehicles);
        }
        else if (choice == 2)
        {
            if (adminLogin())
            {
                adminDashboard(vehicles);
            }
        }
        else if (choice == 3)
        {
            showParkingSlots(vehicles);
        }
        else if (choice == 4)
        {
            saveData(vehicles);

            cout << "\nProgram closed.\n";

            break;
        }
        else
        {
            cout << "\nInvalid choice.\n";
        }
    }


    return 0;
}
