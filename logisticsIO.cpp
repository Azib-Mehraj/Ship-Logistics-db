#include "logisticsIO.hpp"
#include <iostream>
#include <limits>
using namespace std;
//employeeManager constructor
EmployeeManager::EmployeeManager(
    DBConnection& connection,
    const LoggedInUser& user) : 
    db(connection), currentUser(user) {}
// ShipManager constructor
ShipManager::ShipManager(
    DBConnection& connection,
    const LoggedInUser& user) :
    db(connection), currentUser(user) {}

//employee management menu
void EmployeeManager::showMenu() {
    int choice;
    do {
        cout << "\n========== EMPLOYEE MANAGEMENT ==========\n";
        cout << "1. View Employees\n";
        cout << "2. Add Employee\n";
        cout << "3. Update Employee\n";
        cout << "4. Delete Employee\n";
        cout << "0. Back to Main Menu\n";
        cout << "=========================================\n";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        switch (choice) {
            case 1:
                EmployeeManager::viewEmployees();
                break;
    
            case 2:
                EmployeeManager::addEmployee();
                break;
    
            case 3:
                EmployeeManager::updateEmployee();
                break;
    
            case 4:
                EmployeeManager::deleteEmployee();
                break;
    
            case 0:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
            }
    } while (choice!=0);
}

// Ship management menu
void ShipManager::showMenu() {
    int choice;

    do {
        cout << "\n========== SHIP MANAGEMENT ==========\n";
        cout << "1. View Ships\n";
        cout << "2. Add Ship\n";
        cout << "3. Update Ship\n";
        cout << "4. Delete Ship\n";
        cout << "0. Back to Main Menu\n";
        cout << "===================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                viewShips();
                break;

            case 2:
                addShip();
                break;

            case 3:
                updateShip();
                break;

            case 4:
                deleteShip();
                break;

            case 0:
                cout << "Returning to main menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);
}

//logisticsApp constructor
LogisticsApp::LogisticsApp(
    DBConnection& connection, 
    const LoggedInUser& user) :
    db(connection), currentUser(user) {}
// main application menu
void LogisticsApp::run() {
    int choice;
    do {
        cout << "\n========== SHIP LOGISTICS SYSTEM ==========\n";
        cout << "Welcome, " << currentUser.employeeName << "\n";
        cout << "Role: " << currentUser.roleName << "\n\n";

        cout << "1. Employee Management\n";
        cout << "2. Ship Management     \n";
        cout << "3. Route Management (Coming Soon)\n";
        cout << "4. Shipment Management (Coming Soon)\n";
        cout << "0. Logout\n";
        cout << "===========================================\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        switch(choice) {
            case 1: 
            if (hasPermission(currentUser, "MANAGE_EMPLOYEES")) {
                EmployeeManager employees(db, currentUser);
                employees.showMenu();
            }
            else {
                cout << "Access denied.\n";
            }
            break;
            case 2: {
                if (hasPermission(currentUser, "MANAGE_SHIPS")) {
                    ShipManager shipManager(db, currentUser);
                    shipManager.showMenu();
                }
                else {
                    cout << "You do not have permission to manage ships.\n";
                }
                break;
            }
            case 3:
            case 4:
                cout << "This feature is not implemented yet.\n";
                break;
    
            case 0:
                cout << "Logging out...\n";
                break;
    
            default:
                cout << "Invalid choice. Try again.\n"; 
        }
    } while (choice!=0);
}

//employeeManager functions
void EmployeeManager::viewEmployees() {
    try {
        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "SELECT employee_id, employee_name "
            "FROM logistics.employees "
            "ORDER BY employee_id"
        ).execute();

        cout << "\n========== EMPLOYEE LIST ==========\n";
        cout << "ID\tEmployee Name\n";
        cout << "-----------------------------------\n";
        bool found = false;
        for (mysqlx::Row row : result) {
            found = true;
            cout << row[0].get<unsigned int>()
                 << "\t"
                 << row[1].get<string>()
                 << "\n";
        }
        if (!found) {
            cout << "No employees found.\n";
        }
        cout << "===================================\n";
    }
    catch (const exception& error) {
        cerr << "Error retrieving employees: "
             << error.what() << "\n";
    }
}

void EmployeeManager::addEmployee() {
    try {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter employee name: ";
        string name;
        getline(cin, name);
        if (name.empty()) {
            cout << "Employee name cannot be empty.\n";
            return;
        }

        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "INSERT INTO logistics.employees (employee_name) "
            "VALUES (?)"
        ).bind(name).execute();

        cout << "Employee added successfully!\n";
        cout << "New Employee ID: "
             << result.getAutoIncrementValue() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error inserting employee: "
             << error.what() << "\n";
    }
}

void EmployeeManager::updateEmployee() {
    try {
        unsigned int employeeId;
        cout << "Enter employee ID to update: ";
        if (!(cin >> employeeId)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid employee ID.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter new employee name: ";
        string newName;
        getline(cin, newName);
        if(newName.empty()) {
            cout << "Employee name cannot be empty.\n";
            return;
        }
        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "UPDATE logistics.employees "
            "SET employee_name = ? "
            "WHERE employee_id = ? "
        ).bind(newName,employeeId).execute();
        if (result.getAffectedItemsCount() == 0) {
            cout << "No employee found with that ID, "
                 << "or the name is unchanged.\n";
        }
        else {
            cout << "Employee updated successfully!\n";
        }
        
    } catch(const exception& error){
        cerr << "Error updating employee: " 
        << error.what() << "\n";
    }

}

void EmployeeManager::deleteEmployee() {
    if (!hasPermission(currentUser, "DELETE_RECORDS")) {
        cout << "Access denied. You don't have permission to delete records.\n";
        return;
    }
    try {
        unsigned int employeeId;
        cout << "Enter employee ID to delete: ";
        if (!(cin >> employeeId)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid employee ID.\n";
            return;
        }
        cout << "Are you sure you want to delete employee "
             << employeeId << "? (y/n): ";
        char confirmation;
        cin >> confirmation;
        if (confirmation != 'y' && confirmation != 'Y') {
            cout << "Deletion cancelled.\n";
            return;
        }
        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "DELETE FROM logistics.employees "
            "WHERE employee_id = ?"
        ).bind(employeeId).execute();
        if (result.getAffectedItemsCount() == 0) {
            cout << "No employee found with that ID.\n";
        }
        else {
            cout << "Employee deleted successfully!\n";
        }
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error: " << error.what() << "\n";
        if (string(error.what()).find("foreign key constraint") 
            != string::npos) {
            cout << "This employee is associated with other records "
                 << "and cannot be deleted.\n";
        }
    }
    catch (const exception& error) {
        cerr << "Error deleting employee: "
             << error.what() << "\n";
    }
}

// Temporary ship management functions

void ShipManager::viewShips() {
    try {
        mysqlx::Session& session = db.getSession();

        mysqlx::SqlResult result = session.sql(
            "SELECT s.ship_id, s.name, s.uq_imo, "
            "COALESCE(r.route_name, 'Not assigned') "
            "FROM logistics.ship AS s "
            "LEFT JOIN logistics.route AS r "
            "ON s.route_id = r.route_id "
            "ORDER BY s.ship_id"
        ).execute();

        cout << "\n================ SHIP LIST ================\n";
        cout << "ID\tShip Name\tIMO Number\tRoute\n";
        cout << "-------------------------------------------\n";

        bool found = false;

        for (mysqlx::Row row : result) {
            found = true;

            cout << row[0].get<unsigned int>() << "\t"
                 << row[1].get<string>() << "\t"
                 << row[2].get<string>() << "\t"
                 << row[3].get<string>() << "\n";
        }
        if (!found) {
            cout << "No ships found.\n";
        }

        cout << "===========================================\n";
    }
    catch (const exception& error) {
        cerr << "Error retrieving ships: "
             << error.what() << "\n";
    }
}

void ShipManager::addShip() {
    try {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string shipName;
        string imoNumber;
        int routeId;
        // Get ship name
        cout << "Enter ship name: ";
        getline(cin, shipName);
        if (shipName.empty()) {
            cout << "Ship name cannot be empty.\n";
            return;
        }
        // Get IMO number
        cout << "Enter 7-digit IMO number: ";
        getline(cin, imoNumber);
        if (imoNumber.length() != 7 ||
            imoNumber.find_first_not_of("0123456789") != string::npos) {
            cout << "Invalid IMO number. It must contain exactly 7 digits.\n";
            return;
        }
        // Get route ID
        cout << "Enter route ID (0 for no route assigned): ";
        if (!(cin >> routeId) || routeId < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid route ID.\n";
            return;
        }
        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result;
        if (routeId == 0) {
            result = session.sql(
                "INSERT INTO logistics.ship (name, uq_imo, route_id) "
                "VALUES (?, ?, NULL)"
            ).bind(shipName, imoNumber).execute();
        }
        else {
            result = session.sql(
                "INSERT INTO logistics.ship (name, uq_imo, route_id) "
                "VALUES (?, ?, ?)"
            ).bind(shipName, imoNumber, routeId).execute();
        }

        cout << "Ship added successfully!\n";
        cout << "New Ship ID: "
             << result.getAutoIncrementValue() << "\n";
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error: " << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error adding ship: " << error.what() << "\n";
    }
}

void ShipManager::updateShip() {
    try {
        unsigned int shipId;
        string newName;
        string newIMO;
        int routeId;
        // Get ship ID
        cout << "Enter ship ID to update: ";
        if (!(cin >> shipId)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid ship ID.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        // Get new ship name
        cout << "Enter new ship name: ";
        getline(cin, newName);
        if (newName.empty()) {
            cout << "Ship name cannot be empty.\n";
            return;
        }
        // Get new IMO number
        cout << "Enter new 7-digit IMO number: ";
        getline(cin, newIMO);
        if (newIMO.length() != 7 ||
            newIMO.find_first_not_of("0123456789") != string::npos) {
            cout << "Invalid IMO number. It must contain exactly 7 digits.\n";
            return;
        }
        // Get route ID
        cout << "Enter new route ID (0 for no route assigned): ";
        if (!(cin >> routeId) || routeId < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid route ID.\n";
            return;
        }

        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result;
        if (routeId == 0) {
            result = session.sql(
                "UPDATE logistics.ship "
                "SET name = ?, uq_imo = ?, route_id = NULL "
                "WHERE ship_id = ?"
            ).bind(newName, newIMO, shipId).execute();
        }
        else {
            result = session.sql(
                "UPDATE logistics.ship "
                "SET name = ?, uq_imo = ?, route_id = ? "
                "WHERE ship_id = ?"
            ).bind(newName, newIMO, routeId, shipId).execute();
        }
        if (result.getAffectedItemsCount() == 0) {
            cout << "No ship found with that ID, or no changes were made.\n";
        }
        else {
            cout << "Ship updated successfully!\n";
        }
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error: " << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error updating ship: " << error.what() << "\n";
    }
}

void ShipManager::deleteShip() {
    // Check permission
    if (!hasPermission(currentUser, "DELETE_RECORDS")) {
        cout << "You do not have permission to delete ships.\n";
        return;
    }
    try {
        unsigned int shipId;
        cout << "Enter the Ship ID to delete: ";
        if (!(cin >> shipId)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid Ship ID.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        // Ask for confirmation
        char confirmation;
        cout << "Are you sure you want to delete ship "
             << shipId << "? (y/n): ";
        cin >> confirmation;
        if (confirmation != 'y' && confirmation != 'Y') {
            cout << "Ship deletion cancelled.\n";
            return;
        }
        // Connect to database
        mysqlx::Session& session = db.getSession();
        // Delete ship
        mysqlx::SqlResult result = session.sql(
            "DELETE FROM logistics.ship WHERE ship_id = ?"
        ).bind(shipId).execute();
        if (result.getAffectedItemsCount() == 0) {
            cout << "No ship found with that ID.\n";
        }
        else {
            cout << "Ship deleted successfully!\n";
        }
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error: " << error.what() << "\n";

        cout << "The ship may be linked to existing shipments "
             << "or ship assignments and cannot be deleted.\n";
    }
    catch (const exception& error) {
        cerr << "Error deleting ship: " << error.what() << "\n";
    }
}
