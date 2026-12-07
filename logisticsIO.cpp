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
//RouteManager constructor
RouteManager::RouteManager(
    DBConnection& connection,
    const LoggedInUser& user) :
    db(connection), currentUser(user) {}
//ShipmentManager constructor  
ShipmentManager::ShipmentManager(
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
            case 1: viewEmployees(); break;
            case 2: addEmployee(); break;
            case 3: updateEmployee(); break;
            case 4: deleteEmployee(); break;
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
            case 1: viewShips(); break;
            case 2: addShip(); break;
            case 3: updateShip(); break;
            case 4: deleteShip(); break;
            case 0:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice!=0);
}

// Route management menu
void RouteManager::showMenu() {
    int choice;
    do {
        cout << "\n========== ROUTE MANAGEMENT ==========\n";
        cout << "1. View Routes\n";
        cout << "2. Add Route\n";
        cout << "3. Update Route\n";
        cout << "4. Delete Route\n";
        cout << "5. Add Stops to Route\n";
        cout << "0. Back to Main Menu\n";
        cout << "======================================\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        switch (choice) {
            case 1: viewRoutes(); break;
            case 2: addRoute(); break;
            case 3: updateRoute(); break;
            case 4: deleteRoute(); break;
            case 5: addRouteStops(); break;
            case 0:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice!=0);
}

// Shipment management menu
void ShipmentManager::showMenu() {
    int choice;
    do {
        cout << "\n========== SHIPMENT MANAGEMENT ==========\n";
        cout << "1. View Shipments\n";
        cout << "2. Add Shipment\n";
        cout << "3. Update Shipment\n";
        cout << "4. Delete Shipment\n";
        cout << "0. Back to Main Menu\n";
        cout << "=========================================\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        switch (choice) {
            case 1: viewShipments(); break;
            case 2: addShipment(); break;
            case 3: updateShipment(); break;
            case 4: deleteShipment(); break;
            case 0:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice!=0);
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
        cout << "2. Ship Management\n";
        cout << "3. Route Management\n";
        cout << "4. Shipment Management\n";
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
            case 3: {
                if (hasPermission(currentUser, "MANAGE_ROUTES")) {
                    RouteManager routeManager(db, currentUser);
                    routeManager.showMenu();
                }
                else {
                    cout << "You do not have permission to manage routes.\n";
                }
                break;
            }
            case 4: {
                if (hasPermission(currentUser, "MANAGE_SHIPMENTS")) {
                    ShipmentManager shipmentManager(db, currentUser);
                    shipmentManager.showMenu();
                }
                else {
                    cout << "You do not have permission to manage shipments.\n";
                }
                break;
            }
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

//shipManager functions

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

//routeManager functions

void RouteManager::viewRoutes() {
    try {
        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "SELECT r.route_id, r.route_name, "
            "COALESCE("
            "GROUP_CONCAT("
            "CONCAT(rs.sequence_no, '. ', p.port_name) "
            "ORDER BY rs.sequence_no SEPARATOR ' -> '"
            "), 'No stops assigned') AS route_stops "
            "FROM logistics.route AS r "
            "LEFT JOIN logistics.route_stop AS rs "
            "ON r.route_id = rs.route_id "
            "LEFT JOIN logistics.port AS p "
            "ON rs.port_id = p.port_id "
            "GROUP BY r.route_id, r.route_name "
            "ORDER BY r.route_id"
        ).execute();
        cout << "\n================ ROUTE LIST ================\n";
        bool found = false;
        for (mysqlx::Row row : result) {
            found = true;
            cout << "\nRoute ID: "
                 << row[0].get<unsigned int>() << "\n";
            cout << "Route Name: "
                 << row[1].get<string>() << "\n";
            cout << "Stops: "
                 << row[2].get<string>() << "\n";
            cout << "--------------------------------------------\n";
        }
        if (!found) {
            cout << "No routes found.\n";
        }
        cout << "============================================\n";
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error retrieving routes: "
             << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error retrieving routes: "
             << error.what() << "\n";
    }
}

void RouteManager::addRoute() {
    try {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string routeName;
        cout << "Enter route name: ";
        getline(cin, routeName);
        if (routeName.empty()) {
            cout << "Route name cannot be empty.\n";
            return;
        }

        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "INSERT INTO logistics.route (route_name) "
            "VALUES (?)"
        ).bind(routeName).execute();
        cout << "Route added successfully!\n";
        cout << "New Route ID: "
             << result.getAutoIncrementValue() << "\n";
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error adding route: "
             << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error adding route: "
             << error.what() << "\n";
    }
}

void RouteManager::updateRoute() {
    try {
        unsigned int routeId;
        string newRouteName;
        cout << "Enter route ID to update: ";
        if (!(cin >> routeId) || routeId == 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid route ID.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter new route name: ";
        getline(cin, newRouteName);
        if (newRouteName.empty()) {
            cout << "Route name cannot be empty.\n";
            return;
        }

        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "UPDATE logistics.route "
            "SET route_name = ? "
            "WHERE route_id = ?"
        ).bind(newRouteName, routeId).execute();
        if (result.getAffectedItemsCount() == 0) {
            cout << "Route not found, or no changes were made.\n";
        }
        else {
            cout << "Route updated successfully!\n";
        }
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error updating route: "
             << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error updating route: "
             << error.what() << "\n";
    }
}

void RouteManager::deleteRoute() {
    if (!hasPermission(currentUser, "DELETE_RECORDS")) {
        cout << "You do not have permission to delete routes.\n";
        return;
    }

    try {
        unsigned int routeId;
        cout << "Enter route ID to delete: ";
        if (!(cin >> routeId) || routeId == 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid route ID.\n";
            return;
        }
        char confirmation;
        cout << "Are you sure you want to delete route "
             << routeId << "? (y/n): ";

        cin >> confirmation;
        if (confirmation != 'y' && confirmation != 'Y') {
            cout << "Deletion cancelled.\n";
            return;
        }
        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "DELETE FROM logistics.route "
            "WHERE route_id = ?"
        ).bind(routeId).execute();
        if (result.getAffectedItemsCount() == 0) {
            cout << "No route found with that ID.\n";
        }
        else {
            cout << "Route deleted successfully!\n";
        }
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error deleting route: "
             << error.what() << "\n";

        cout << "The route may be referenced by existing "
             << "ships or route stops.\n";
    }
    catch (const exception& error) {
        cerr << "Error deleting route: "
             << error.what() << "\n";
    }
}

void RouteManager::viewPorts() {
    try {
        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "SELECT port_id, port_name "
            "FROM logistics.port "
            "ORDER BY port_id"
        ).execute();
        cout << "\n========== AVAILABLE PORTS ==========\n";
        cout << "ID\tPort Name\n";
        cout << "-------------------------------------\n";
        bool found = false;
        for (mysqlx::Row row : result) {
            found = true;
            cout << row[0].get<unsigned int>() << "\t"
                 << row[1].get<string>() << "\n";
        }
        if (!found) {
            cout << "No ports found.\n";
        }
        cout << "=====================================\n";
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error retrieving ports: "
             << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error retrieving ports: "
             << error.what() << "\n";
    }
}

void RouteManager::addRouteStops() {
    mysqlx::Session& session = db.getSession();
    bool transactionStarted = false;
    try {
        unsigned int routeId;
        int numberOfStops;
        // Display available ports
        viewPorts();
        // Get route ID
        cout << "\nEnter route ID: ";
        if (!(cin >> routeId) || routeId == 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid route ID.\n";
            return;
        }
        // Check whether route exists
        mysqlx::SqlResult routeResult = session.sql(
            "SELECT COUNT(*) FROM logistics.route "
            "WHERE route_id = ?"
        ).bind(routeId).execute();
        mysqlx::Row routeRow = routeResult.fetchOne();
        if (routeRow[0].get<unsigned int>() == 0) {
            cout << "Route not found.\n";
            return;
        }
        // Get number of stops
        cout << "How many stops do you want to add? ";
        if (!(cin >> numberOfStops) || numberOfStops <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid number of stops.\n";
            return;
        }
        // Find the current highest sequence number
        mysqlx::SqlResult sequenceResult = session.sql(
            "SELECT COALESCE(MAX(sequence_no), 0) "
            "FROM logistics.route_stop "
            "WHERE route_id = ?"
        ).bind(routeId).execute();
        mysqlx::Row sequenceRow = sequenceResult.fetchOne();
        unsigned int nextSequence =
            sequenceRow[0].get<unsigned int>() + 1;

        // Start transaction
        session.startTransaction();
        transactionStarted = true;
        // Insert each stop
        for (int i = 0; i < numberOfStops; i++) {
            int portId;
            cout << "Enter port ID for stop "
                 << nextSequence << ": ";
            if (!(cin >> portId) || portId <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                session.rollback();
                transactionStarted = false;
                cout << "Invalid port ID. Operation cancelled.\n";
                return;
            }

            session.sql(
                "INSERT INTO logistics.route_stop "
                "(sequence_no, route_id, port_id) "
                "VALUES (?, ?, ?)"
            ).bind(nextSequence, routeId, portId).execute();
            cout << "Stop added successfully.\n";
            nextSequence++;
        }
        // Save all inserted stops
        session.commit();
        transactionStarted = false;
        cout << "\nAll stops added successfully!\n";
    }
    catch (const mysqlx::Error& error) {
        if (transactionStarted) {
            try {
                session.rollback();
            }
            catch (...) {}
        }
        cerr << "Database error adding route stops: "
             << error.what() << "\n";
    }
    catch (const exception& error) {
        if (transactionStarted) {
            try {
                session.rollback();
            }
            catch (...) {}
        }
        cerr << "Error adding route stops: "
             << error.what() << "\n";
    }
}

//ShipmentManager functions

void ShipmentManager::viewShipments() {
    try {
        mysqlx::Session& session = db.getSession();
        mysqlx::SqlResult result = session.sql(
            "SELECT sh.shipment_id, "
            "sh.sender_name, "
            "sh.receiver_name, "
            "sh.weight, "
            "sh.cargo_type, "
            "DATE_FORMAT(sh.booking_date, '%Y-%m-%d'), "
            "sh.current_status, "
            "COALESCE(s.name, 'Not assigned') "
            "FROM logistics.shipment AS sh "
            "LEFT JOIN logistics.ship AS s "
            "ON sh.ship_id = s.ship_id "
            "ORDER BY sh.shipment_id"
        ).execute();
        cout << "\n========== SHIPMENT LIST ==========\n";
        bool found = false;

        for (mysqlx::Row row : result) {
            found = true;
            cout << "\nShipment ID: "
                 << row[0].get<unsigned int>() << "\n";
            cout << "Sender: "
                 << row[1].get<string>() << "\n";
            cout << "Receiver: "
                 << row[2].get<string>() << "\n";
            cout << "Weight: "
                 << row[3].get<double>() << "\n";
            cout << "Cargo Type: "
                 << row[4].get<string>() << "\n";
            cout << "Booking Date: "
                 << row[5].get<string>() << "\n";
            cout << "Status: "
                 << row[6].get<string>() << "\n";
            cout << "Assigned Ship: "
                 << row[7].get<string>() << "\n";
            cout << "-----------------------------------\n";
        }
        if (!found) {
            cout << "No shipments found.\n";
        }
        cout << "===================================\n";
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error retrieving shipments: "
             << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error retrieving shipments: "
             << error.what() << "\n";
    }
}

void ShipmentManager::addShipment() {
    try {
        mysqlx::Session& session = db.getSession();
        string senderName; //inputs
        string receiverName;
        string cargoType;
        string bookingDate;
        string status;
        double weight;
        int statusChoice;
        int shipId;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n========== ADD SHIPMENT ==========\n";
        cout << "Enter sender name: ";
        getline(cin, senderName);
        cout << "Enter receiver name: ";
        getline(cin, receiverName);
        cout << "Enter cargo weight: ";
        if (!(cin >> weight) || weight <= 0) {
            cout << "Invalid weight. Weight must be greater than 0.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter cargo type: ";
        getline(cin, cargoType);
        cout << "Enter booking date (YYYY-MM-DD): ";
        getline(cin, bookingDate);
        if (bookingDate.length() != 10 ||
            bookingDate[4] != '-' ||
            bookingDate[7] != '-') {
            cout << "Invalid date format. Use YYYY-MM-DD.\n";
            return;
        }
        for (int i = 0; i < 10; i++) {
            if (i == 4 || i == 7) {
                continue;
            }

            if (!isdigit(static_cast<unsigned char>(bookingDate[i]))) {
                cout << "Invalid date format. Use YYYY-MM-DD.\n";
                return;
            }
        }

        cout << "\nSelect shipment status:\n";
        cout << "1. Booked\n";
        cout << "2. In Transit\n";
        cout << "3. Delivered\n";
        cout << "4. Cancelled\n";
        cout << "Enter choice: ";
        if (!(cin >> statusChoice) ||
            statusChoice < 1 || statusChoice > 4) {
            cout << "Invalid status choice.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        switch (statusChoice) {
        case 1: status = "Booked"; break;
        case 2: status = "In Transit"; break;
        case 3: status = "Delivered"; break;
        case 4: status = "Cancelled"; break;
        }
        cout << "Enter ship ID (0 for no ship assigned): ";
        if (!(cin >> shipId) || shipId < 0) {
            cout << "Invalid ship ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        auto result = session.sql(
            "INSERT INTO logistics.shipment "
            "(sender_name, receiver_name, weight, cargo_type, "
            "booking_date, current_status, ship_id) "
            "VALUES (?, ?, ?, ?, ?, ?, NULLIF(?, 0))"
        )
        .bind(
            senderName,
            receiverName,
            weight,
            cargoType,
            bookingDate,
            status,
            shipId
        ).execute();
        cout << "\nShipment added successfully!\n";
        cout << "New Shipment ID: "
             << result.getAutoIncrementValue() << "\n";
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error adding shipment: "
             << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error adding shipment: "
             << error.what() << "\n";
    }
}

void ShipmentManager::updateShipment() {
    try {
        mysqlx::Session& session = db.getSession();
        unsigned int shipmentId; //inputs
        string senderName;
        string receiverName;
        string cargoType;
        string bookingDate;
        string status;
        double weight;
        int statusChoice;
        int shipId;
        cout << "\n========== UPDATE SHIPMENT ==========\n";
        cout << "Enter shipment ID to update: ";
        if (!(cin >> shipmentId) || shipmentId == 0) {
            cout << "Invalid shipment ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        auto check = session.sql(
            "SELECT shipment_id FROM logistics.shipment WHERE shipment_id = ?"
        ).bind(shipmentId).execute();

        if (check.count() == 0) {
            cout << "Shipment not found.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter new sender name: ";
        getline(cin, senderName);
        cout << "Enter new receiver name: ";
        getline(cin, receiverName);
        cout << "Enter new cargo weight: ";
        if (!(cin >> weight) || weight <= 0) {
            cout << "Invalid weight. Weight must be greater than 0.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter new cargo type: ";
        getline(cin, cargoType);
        cout << "Enter new booking date (YYYY-MM-DD): ";
        getline(cin, bookingDate);
        if (bookingDate.length() != 10 ||
            bookingDate[4] != '-' ||
            bookingDate[7] != '-') {
            cout << "Invalid date format. Use YYYY-MM-DD.\n";
            return;
        }
        for (int i = 0; i < 10; i++) {
            if (i == 4 || i == 7) continue;
            if (!isdigit(static_cast<unsigned char>(bookingDate[i]))) {
                cout << "Invalid date format. Use YYYY-MM-DD.\n";
                return;
            }
        }

        cout << "\nSelect new shipment status:\n";
        cout << "1. Booked\n";
        cout << "2. In Transit\n";
        cout << "3. Delivered\n";
        cout << "4. Cancelled\n";
        cout << "Enter choice: ";
        if (!(cin >> statusChoice) ||
            statusChoice < 1 || statusChoice > 4) {
            cout << "Invalid status choice.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        switch (statusChoice) {
        case 1: status = "Booked"; break;
        case 2: status = "In Transit"; break;
        case 3: status = "Delivered"; break;
        case 4: status = "Cancelled"; break;
        }

        cout << "Enter new ship ID (0 for no ship assigned): ";
        if (!(cin >> shipId) || shipId < 0) {
            cout << "Invalid ship ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        session.sql(
            "UPDATE logistics.shipment SET "
            "sender_name = ?, receiver_name = ?, weight = ?, "
            "cargo_type = ?, booking_date = ?, current_status = ?, "
            "ship_id = NULLIF(?, 0) "
            "WHERE shipment_id = ?"
        )
        .bind(
            senderName,
            receiverName,
            weight,
            cargoType,
            bookingDate,
            status,
            shipId,
            shipmentId
        ).execute();

        cout << "\nShipment updated successfully!\n";
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error updating shipment: "
             << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error updating shipment: "
             << error.what() << "\n";
    }
}

void ShipmentManager::deleteShipment() {
    if (!hasPermission(currentUser, "DELETE_RECORDS")) {
        cout << "You do not have permission to delete shipments.\n";
        return;
    }
    try {
        mysqlx::Session& session = db.getSession();
        unsigned int shipmentId;
        char confirmation;

        cout << "\n========== DELETE SHIPMENT ==========\n";
        cout << "Enter shipment ID to delete: ";
        if (!(cin >> shipmentId) || shipmentId == 0) {
            cout << "Invalid shipment ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        auto check = session.sql(
            "SELECT shipment_id FROM logistics.shipment "
            "WHERE shipment_id = ?"
        ).bind(shipmentId).execute();

        if (check.count() == 0) {
            cout << "Shipment not found.\n";
            return;
        }
        cout << "Are you sure you want to delete shipment "
             << shipmentId << "? (Y/N): ";
        cin >> confirmation;
        if (confirmation != 'Y' && confirmation != 'y') {
            cout << "Deletion cancelled.\n";
            return;
        }

        session.sql(
            "DELETE FROM logistics.shipment WHERE shipment_id = ?"
        ).bind(shipmentId).execute();
        cout << "Shipment deleted successfully.\n";
    }
    catch (const mysqlx::Error& error) {
        cerr << "Database error deleting shipment: "
             << error.what() << "\n";
    }
    catch (const exception& error) {
        cerr << "Error deleting shipment: "
             << error.what() << "\n";
    }
}