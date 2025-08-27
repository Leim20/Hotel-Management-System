#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int isValidPassword(char* password) {
    int len = strlen(password);
    if (len < 6) {
        printf("Password must be at least 6 characters long.\n");
        return 0;
    }
    if (len > 20) {
        printf("Password must be less than 20 characters.\n");
        return 0;
    }
    return 1;
}

int userExists(char* filename, char* username) {
    FILE *file = fopen(filename, "r");
    if (!file) return 0;
    
    char buffer[100], fileUser[50], filePass[50];
    while (fgets(buffer, sizeof(buffer), file)) {
        sscanf(buffer, "%49s %49s", fileUser, filePass);
        if (strcmp(fileUser, username) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

void file_write() {
    FILE *filePointer;
    char login_admin[50];
    char password_admin[50];
    char confirm_password[50];
    char file_name[100];
    char type_user[50];

    printf("\n=== REGISTER NEW USER ===\n");
    printf("Enter type of user (guest, customer, staff): ");
    scanf("%49s", type_user);

    if (strcmp(type_user, "guest") != 0 && strcmp(type_user, "customer") != 0 && strcmp(type_user, "staff") != 0) {
        printf("ERROR: Invalid user type. Must be 'guest', 'customer', or 'staff'.\n");
        return;
    }

    snprintf(file_name, sizeof(file_name), "%s_users.txt", type_user);

    // Get and validate username
    do {
        printf("Enter the new user name (3-20 characters): ");
        scanf("%49s", login_admin);
        
        if (strlen(login_admin) < 3 || strlen(login_admin) > 20) {
            printf("Username must be 3-20 characters long.\n");
            continue;
        }
        
        if (userExists(file_name, login_admin)) {
            printf("ERROR: Username '%s' already exists.\n", login_admin);
            continue;
        }
        
        break;
    } while (1);

    // Get and validate password
    do {
        printf("Enter password (6-20 characters): ");
        scanf("%49s", password_admin);
        
        if (!isValidPassword(password_admin)) {
            continue;
        }
        
        printf("Confirm password: ");
        scanf("%49s", confirm_password);
        
        if (strcmp(password_admin, confirm_password) != 0) {
            printf("ERROR: Passwords do not match. Try again.\n");
            continue;
        }
        
        break;
    } while (1);

    // Confirm registration
    printf("\n=== CONFIRM REGISTRATION ===\n");
    printf("User Type: %s\n", type_user);
    printf("Username: %s\n", login_admin);
    printf("Proceed with registration? (y/n): ");
    
    char confirm;
    scanf(" %c", &confirm);
    if (confirm != 'y' && confirm != 'Y') {
        printf("Registration cancelled.\n");
        return;
    }

    filePointer = fopen(file_name, "a");
    if (filePointer == NULL) {
        printf("ERROR: Failed to open user database file.\n");
        perror("File error");
        return;
    }

    fprintf(filePointer, "%s %s\n", login_admin, password_admin);
    fclose(filePointer);

    printf("✓ User '%s' registered successfully as '%s'!\n", login_admin, type_user);
}




void user_manage_file() {
    char user_type[50];
    char file_name[100];
    char login_admin[50];
    char new_login[50];
    char updated_content[50];
    char action;

    printf("\n=== MANAGE EXISTING USER ===\n");
    printf("Enter type of user (guest, customer, staff): ");
    scanf("%49s", user_type);

    if (strcmp(user_type, "guest") != 0 && strcmp(user_type, "customer") != 0 && strcmp(user_type, "staff") != 0) {
        printf("ERROR: Invalid user type. Must be 'guest', 'customer', or 'staff'.\n");
        return;
    }

    snprintf(file_name, sizeof(file_name), "%s_users.txt", user_type);

    printf("Enter action:\n");
    printf("  u - Update password\n");
    printf("  l - Change username\n");
    printf("  r - Remove user\n");
    printf("Choice: ");
    scanf(" %c", &action);
    
    if (action != 'u' && action != 'l' && action != 'r') {
        printf("ERROR: Invalid action. Must be 'u', 'l', or 'r'.\n");
        return;
    }

    printf("Enter the username to modify: ");
    scanf("%49s", login_admin);

    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    FILE *temp_file = fopen("temp.txt", "w");
    if (temp_file == NULL) {
        perror("Error opening temporary file");
        fclose(file);
        return;
    }

    char buffer[100];
    int user_found = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char file_login[50];
        char file_password[50];
        sscanf(buffer, "%49s %49s", file_login, file_password);

        if (strcmp(file_login, login_admin) == 0) {
            user_found = 1;
            if (action == 'u') {
                char confirm_password[50];
                do {
                    printf("Enter new password (6-20 characters): ");
                    scanf("%49s", updated_content);
                    
                    if (!isValidPassword(updated_content)) {
                        continue;
                    }
                    
                    printf("Confirm new password: ");
                    scanf("%49s", confirm_password);
                    
                    if (strcmp(updated_content, confirm_password) != 0) {
                        printf("ERROR: Passwords do not match. Try again.\n");
                        continue;
                    }
                    break;
                } while (1);

                fprintf(temp_file, "%s %s\n", login_admin, updated_content);
                printf("✓ User password updated successfully.\n");
            } else if (action == 'l') {
                do {
                    printf("Enter new username (3-20 characters): ");
                    scanf("%49s", new_login);
                    
                    if (strlen(new_login) < 3 || strlen(new_login) > 20) {
                        printf("Username must be 3-20 characters long.\n");
                        continue;
                    }
                    
                    if (userExists(file_name, new_login)) {
                        printf("ERROR: Username '%s' already exists.\n", new_login);
                        continue;
                    }
                    break;
                } while (1);

                fprintf(temp_file, "%s %s\n", new_login, file_password);
                printf("✓ Username changed from '%s' to '%s' successfully.\n", login_admin, new_login);
            } else if (action == 'r') {
                printf("WARNING: This will permanently delete user '%s'.\n", login_admin);
                printf("Are you sure? (y/n): ");
                char confirm;
                scanf(" %c", &confirm);
                if (confirm == 'y' || confirm == 'Y') {
                    printf("✓ User '%s' removed successfully.\n", login_admin);
                } else {
                    fprintf(temp_file, "%s", buffer);
                    printf("User deletion cancelled.\n");
                }
            }
        } else {
            fprintf(temp_file, "%s", buffer);
        }
    }

    fclose(file);
    fclose(temp_file);

    if (!user_found) {
        printf("ERROR: User '%s' not found in %s users.\n", login_admin, user_type);
        remove("temp.txt");
    } else {
        if (remove(file_name) != 0) {
            printf("ERROR: Failed to update user database.\n");
            remove("temp.txt");
            return;
        }
        if (rename("temp.txt", file_name) != 0) {
            printf("ERROR: Failed to save changes.\n");
            return;
        }
        printf("Changes saved successfully.\n");
    }
}



void manage_hotel_rooms() {
    char action;
    char room_number[50];
    char room_size[50];
    char room_price[50];
    char room_availability[50];
    char room_details[200];
    const char *file_name = "hotel_rooms.txt";

    printf("Enter action (a: add, u: update, r: remove): \n");
    scanf(" %c", &action);

    printf("Enter room number: \n");
    scanf("%49s", room_number);

    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        if (action != 'a') {
            perror("Error opening file");
            return;
        }
    }

    FILE *temp_file = fopen("temp.txt", "w");
    if (temp_file == NULL) {
        perror("Error opening temporary file");
        if (file != NULL) fclose(file);
        return;
    }

    int room_found = 0;
    char buffer[250];

    if (file != NULL) {
        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            char existing_room_number[50];
            sscanf(buffer, "%49s", existing_room_number);

            if (strcmp(existing_room_number, room_number) == 0) {
                room_found = 1;
                if (action == 'u') {
                    printf("Enter new room size: \n");
                    scanf("%49s", room_size);
                    printf("Enter new room price: \n");
                    scanf("%49s", room_price);
                    printf("Enter new room availability: \n");
                    scanf("%49s", room_availability);

                    snprintf(room_details, sizeof(room_details), "%s, %s, %s, %s", room_number, room_size, room_price, room_availability);
                    fprintf(temp_file, "%s\n", room_details);
                    printf("Room updated successfully.\n");
                } else if (action == 'r') {
                    printf("Room removed successfully.\n");
                } else {
                    fprintf(temp_file, "%s", buffer);
                }
            } else {
                fprintf(temp_file, "%s", buffer);
            }
        }
        fclose(file);
    }

    if (action == 'a' && !room_found) {
        printf("Enter room size: \n");
        scanf("%49s", room_size);
        printf("Enter room price: \n");
        scanf("%49s", room_price);
        printf("Enter room availability: \n");
        scanf("%49s", room_availability);

        snprintf(room_details, sizeof(room_details), "%s, %s, %s, %s", room_number, room_size, room_price, room_availability);
        fprintf(temp_file, "%s\n", room_details);
        printf("Room added successfully.\n");
    } else if (action == 'a' && room_found) {
        printf("Room already exists. Use update action instead.\n");
    } else if (!room_found && action != 'a') {
        printf("Room not found.\n");
    }

    fclose(temp_file);
    remove(file_name);
    rename("temp.txt", file_name);
}






void user_manage_file();
void check();
void checkIn();
void checkOut();
void viewAllBookings();
void viewRoomStatus();
void searchCustomer();

// Input validation functions for staff
int isValidDate(char* date);
int isValidRoomId(char* roomId);
void clearInputBuffer();

// Input validation functions implementation
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int isValidDate(char* date) {
    if (strlen(date) != 10) return 0;
    if (date[4] != '-' || date[7] != '-') return 0;
    
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (date[i] < '0' || date[i] > '9') return 0;
    }
    
    int year, month, day;
    sscanf(date, "%d-%d-%d", &year, &month, &day);
    
    if (year < 2020 || year > 2030) return 0;
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0;
    
    return 1;
}

int isValidRoomId(char* roomId) {
    if (strlen(roomId) == 0 || strlen(roomId) > 10) return 0;
    
    for (int i = 0; i < strlen(roomId); i++) {
        if (!isalnum(roomId[i])) return 0;
    }
    
    return 1;
}

int hotelStaff()
{
    int InputOfchoices;
    while (1) // Loop until the user decides to exit
    {
        printf("\n========== HOTEL STAFF MENU ==========\n");
        printf("1. Check-in Guest\n");
        printf("2. Check-out Guest\n");
        printf("3. View Booking History\n");
        printf("4. View Room Status\n");
        printf("5. Search Customer Information\n");
        printf("6. Exit\n");
        printf("======================================\n");
        printf("Enter your choice (1-6): ");
        scanf("%d", &InputOfchoices);

        switch (InputOfchoices)
        {
            case 1:
                checkIn();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                viewAllBookings();
                break;
            case 4:
                viewRoomStatus();
                break;
            case 5:
                searchCustomer();
                break;
            case 6:
                printf("Exiting staff menu...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void checkIn()
{
    char customername[50], numberOfRoom[10], checkInDate[11], kind[10], statusofinfo[15];
    int rate, found = 0;

    printf("\n=== CHECK-IN PROCESS ===\n");
    
    // Get and validate customer name
    printf("Enter Customer Name: ");
    scanf("%49s", customername);
    
    // Get and validate room ID
    do {
        printf("Enter Room ID: ");
        scanf("%9s", numberOfRoom);
        if (!isValidRoomId(numberOfRoom)) {
            printf("Invalid room ID. Please use alphanumeric characters only.\n");
        }
    } while (!isValidRoomId(numberOfRoom));
    
    // Get and validate check-in date
    do {
        printf("Enter Check-in Date (YYYY-MM-DD): ");
        scanf("%10s", checkInDate);
        if (!isValidDate(checkInDate)) {
            printf("Invalid date format. Please use YYYY-MM-DD format.\n");
        }
    } while (!isValidDate(checkInDate));
// read file in hotel_room txt
    FILE *roomsFile = fopen("hotel_rooms.txt", "r+");
    if (!roomsFile)
    {
        perror("Unable to open hotel_rooms.txt");
        return;
    }

    char buffer[200], updatedRooms[2000] = "";
    while (fgets(buffer, sizeof(buffer), roomsFile))
    {
        char fileRoomId[10], fileType[10];
        int fileRate;
        char fileStatus[15];

        sscanf(buffer, "%[^,], %[^,], %dRM, %s", fileRoomId, fileType, &fileRate, fileStatus);
        if (strcmp(numberOfRoom, fileRoomId) == 0)
        {
            found = 1;
            rate = fileRate;
            strcpy(kind, fileType);
            strcpy(statusofinfo, "no");
            sprintf(buffer, "%s, %s, %dRM, %s\n", numberOfRoom, kind, rate, statusofinfo);
        }
        strcat(updatedRooms, buffer);
    }

    if (!found)
    {
        printf("ERROR: Room ID '%s' not found in the system.\n", numberOfRoom);
        fclose(roomsFile);
        return;
    }

    // Confirm check-in details
    printf("\n=== CONFIRM CHECK-IN DETAILS ===\n");
    printf("Customer: %s\n", customername);
    printf("Room: %s (%s)\n", numberOfRoom, kind);
    printf("Rate: %d RM\n", rate);
    printf("Check-in Date: %s\n", checkInDate);
    printf("Proceed with check-in? (y/n): ");
    
    char confirm;
    scanf(" %c", &confirm);
    if (confirm != 'y' && confirm != 'Y') {
        printf("Check-in cancelled.\n");
        fclose(roomsFile);
        return;
    }

    // Update room file
    if (freopen("hotel_rooms.txt", "w", roomsFile) == NULL) {
        printf("ERROR: Failed to update room file.\n");
        fclose(roomsFile);
        return;
    }
    fputs(updatedRooms, roomsFile);
    fclose(roomsFile);

    // Add to reservation file
    FILE *bookingFile = fopen("reservation.txt", "a");
    if (!bookingFile)
    {
        printf("ERROR: Unable to save reservation details.\n");
        perror("File error");
        return;
    }

    fprintf(bookingFile, "%s, %s, %s, %dRM, %s, \n", customername, numberOfRoom, kind, rate, checkInDate);
    fclose(bookingFile);

    printf("\n✓ CHECK-IN COMPLETED SUCCESSFULLY!\n");
    printf("Customer '%s' checked into room %s.\n", customername, numberOfRoom);
}

void checkOut() {
    char customername[50], numberOfRoom[10], checkInDate[11], checkOutDate[11];
    int found = 0;

    printf("\n=== CHECK-OUT PROCESS ===\n");
    
    // Get and validate customer name
    printf("Enter Customer Name: ");
    scanf("%49s", customername);
    
    // Get and validate room ID
    do {
        printf("Enter Room ID: ");
        scanf("%9s", numberOfRoom);
        if (!isValidRoomId(numberOfRoom)) {
            printf("Invalid room ID. Please use alphanumeric characters only.\n");
        }
    } while (!isValidRoomId(numberOfRoom));
    
    // Get and validate check-in date
    do {
        printf("Enter Check-in Date (YYYY-MM-DD): ");
        scanf("%10s", checkInDate);
        if (!isValidDate(checkInDate)) {
            printf("Invalid date format. Please use YYYY-MM-DD format.\n");
        }
    } while (!isValidDate(checkInDate));
    
    // Get and validate check-out date
    do {
        printf("Enter Check-out Date (YYYY-MM-DD): ");
        scanf("%10s", checkOutDate);
        if (!isValidDate(checkOutDate)) {
            printf("Invalid date format. Please use YYYY-MM-DD format.\n");
        }
    } while (!isValidDate(checkOutDate));

    FILE *bookingFile = fopen("reservation.txt", "r");
    if (!bookingFile) {
        perror("Unable to open reservation.txt");
        return;
    }

    FILE *tempBookingFile = fopen("temp_reservation.txt", "w");
    if (!tempBookingFile) {
        perror("Unable to create temp_reservation.txt");
        fclose(bookingFile);
        return;
    }

    char cushion[200];
    while (fgets(cushion, sizeof(cushion), bookingFile)) {
        char filecustomer[50], fileRoomNo[10], fileType[10], fileCheckInDate[11], fileCheckOutDate[11];
        int fileRate;

        sscanf(cushion, "%[^,], %[^,], %[^,], %dRM, %[^,], %[^\n]", filecustomer, fileRoomNo, fileType, &fileRate, fileCheckInDate, fileCheckOutDate);

        if (strcmp(customername, filecustomer) == 0 && strcmp(numberOfRoom, fileRoomNo) == 0 && strcmp(checkInDate, fileCheckInDate) == 0) {
            found = 1;
            sprintf(cushion, "%s, %s, %s, %dRM, %s, %s\n", filecustomer, fileRoomNo, fileType, fileRate, fileCheckInDate, checkOutDate);
        }

        fputs(cushion, tempBookingFile);
    }

    fclose(bookingFile);
    fclose(tempBookingFile);

    if (found) {
        remove("reservation.txt");
        rename("temp_reservation.txt", "reservation.txt");
        printf("\n✓ CHECK-OUT COMPLETED SUCCESSFULLY!\n");
        printf("Customer '%s' checked out from room %s.\n", customername, numberOfRoom);
    } else {
        remove("temp_reservation.txt");
        printf("\nERROR: Booking not found.\n");
        printf("Please verify the customer name, room ID, and check-in date.\n");
        return;
    }

    FILE *roomsFile = fopen("hotel_rooms.txt", "r");
    if (!roomsFile) {
        perror("Unable to open hotel_rooms.txt");
        return;
    }

    FILE *tempRoomsFile = fopen("temp_hotel_rooms.txt", "w");
    if (!tempRoomsFile) {
        perror("Unable to create temp_hotel_rooms.txt");
        fclose(roomsFile);
        return;
    }

    while (fgets(cushion, sizeof(cushion), roomsFile)) {
        char fileRoomId[10], fileType[10], fileStatus[15];
        int fileRate;

        sscanf(cushion, "%[^,], %[^,], %dRM, %s", fileRoomId, fileType, &fileRate, fileStatus);

        if (strcmp(numberOfRoom, fileRoomId) == 0) {
            strcpy(fileStatus, "yes");
            sprintf(cushion, "%s, %s, %dRM, %s\n", fileRoomId, fileType, fileRate, fileStatus);
        }

        fputs(cushion, tempRoomsFile);
    }

    fclose(roomsFile);
    fclose(tempRoomsFile);

    remove("hotel_rooms.txt");
    rename("temp_hotel_rooms.txt", "hotel_rooms.txt");

    printf("Room status updated successfully.\n");
}

void viewAllBookings() {
    FILE *reservationFile = fopen("reservation.txt", "r");
    if (!reservationFile) {
        printf("ERROR: Unable to open reservation file.\n");
        printf("No bookings found or file doesn't exist.\n");
        return;
    }

    char cushion[200];
    int bookingCount = 0;
    
    printf("\n=== ALL BOOKINGS ===\n");
    printf("%-15s %-8s %-10s %-8s %-12s %-12s\n", 
           "Customer", "Room", "Type", "Rate", "Check-in", "Check-out");
    printf("=======================================================================\n");
    
    while (fgets(cushion, sizeof(cushion), reservationFile)) {
        char customer[50], room[10], type[10], checkin[12], checkout[12];
        int rate;
        
        sscanf(cushion, "%[^,], %[^,], %[^,], %dRM, %[^,], %[^\n]", 
               customer, room, type, &rate, checkin, checkout);
        
        printf("%-15s %-8s %-10s %d RM    %-12s %-12s\n", 
               customer, room, type, rate, checkin, checkout);
        bookingCount++;
    }
    
    if (bookingCount == 0) {
        printf("No bookings found.\n");
    } else {
        printf("=======================================================================\n");
        printf("Total bookings: %d\n", bookingCount);
    }
    
    fclose(reservationFile);
}

void viewRoomStatus() {
    FILE *roomsFile = fopen("hotel_rooms.txt", "r");
    if (!roomsFile) {
        printf("ERROR: Unable to open hotel rooms file.\n");
        printf("No room data found or file doesn't exist.\n");
        return;
    }

    char buffer[200];
    int totalRooms = 0, occupiedRooms = 0, availableRooms = 0;
    
    printf("\n=== ROOM STATUS REPORT ===\n");
    printf("%-8s %-10s %-10s %-12s\n", "Room ID", "Type", "Rate", "Status");
    printf("=============================================\n");
    
    while (fgets(buffer, sizeof(buffer), roomsFile)) {
        char roomId[10], type[15], status[10];
        int rate;
        
        sscanf(buffer, "%[^,], %[^,], %dRM, %s", roomId, type, &rate, status);
        
        const char* statusText;
        if (strcmp(status, "yes") == 0) {
            statusText = "Available";
            availableRooms++;
        } else {
            statusText = "Occupied";
            occupiedRooms++;
        }
        
        printf("%-8s %-10s %-10d %-12s\n", roomId, type, rate, statusText);
        totalRooms++;
    }
    
    printf("=============================================\n");
    printf("SUMMARY:\n");
    printf("Total Rooms: %d\n", totalRooms);
    printf("Available: %d\n", availableRooms);
    printf("Occupied: %d\n", occupiedRooms);
    printf("Occupancy Rate: %.1f%%\n", 
           totalRooms > 0 ? (float)occupiedRooms/totalRooms*100 : 0);
    
    fclose(roomsFile);
}

void searchCustomer() {
    char searchName[50];
    int found = 0;
    
    printf("\n=== CUSTOMER SEARCH ===\n");
    printf("Enter customer name to search: ");
    scanf("%49s", searchName);
    
    FILE *reservationFile = fopen("reservation.txt", "r");
    if (!reservationFile) {
        printf("ERROR: Unable to open reservation file.\n");
        return;
    }
    
    char buffer[200];
    printf("\n--- SEARCH RESULTS FOR: %s ---\n", searchName);
    printf("%-15s %-8s %-10s %-8s %-12s %-12s\n", 
           "Customer", "Room", "Type", "Rate", "Check-in", "Check-out");
    printf("=======================================================================\n");
    
    while (fgets(buffer, sizeof(buffer), reservationFile)) {
        char customer[50], room[10], type[10], checkin[12], checkout[12];
        int rate;
        
        sscanf(buffer, "%[^,], %[^,], %[^,], %dRM, %[^,], %[^\n]", 
               customer, room, type, &rate, checkin, checkout);
        
        // Case-insensitive search
        char customerLower[50], searchLower[50];
        strcpy(customerLower, customer);
        strcpy(searchLower, searchName);
        
        for (int i = 0; customerLower[i]; i++) {
            customerLower[i] = tolower(customerLower[i]);
        }
        for (int i = 0; searchLower[i]; i++) {
            searchLower[i] = tolower(searchLower[i]);
        }
        
        if (strstr(customerLower, searchLower) != NULL) {
            printf("%-15s %-8s %-10s %d RM    %-12s %-12s\n", 
                   customer, room, type, rate, checkin, checkout);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No bookings found for customer: %s\n", searchName);
    }
    
    printf("=======================================================================\n");
    fclose(reservationFile);
}






















//customer part

#define MAX_NAME_LENGTH 50
#define MAX_CUSTOMERS 100
#define MAX_ROOMS 100

// Room structure
typedef struct
{
    int room_number;
    int is_reserved;
    char reserved_by[MAX_NAME_LENGTH];
} Room;

// Customer structure
typedef struct
{
    char name[MAX_NAME_LENGTH];
    char password[MAX_NAME_LENGTH];
    int logged_in;
    int reserved_room;
} Customer;

Customer customers[MAX_CUSTOMERS];
Room rooms[MAX_ROOMS];
int num_customers = 0;  
int num_rooms = 100; // Assume there are 100 rooms
Customer* current_customer = NULL;

// Function declarations
void customer_login();
void customer_logout();
void customer_menu();
void search_rooms();
void makeReservation();
void cancelReservation();
void viewReservations();
void file_write();
void user_manage_file();
void manage_hotel_rooms();




void load_customers()
{
    FILE *file = fopen("customer_users.txt", "r");
    if (file == NULL)
    {
        perror("Error opening customer_users.txt");
        return;
    }

    num_customers = 0;
    while (fscanf(file, "%s %s", customers[num_customers].name, customers[num_customers].password) == 2)
    {
        customers[num_customers].logged_in = 0;
        customers[num_customers].reserved_room = -1;
        num_customers++;
    }

    fclose(file);
}





// Customer login function
void customer_login() 
{
    load_customers();


    char customer_name[MAX_NAME_LENGTH];
    char customer_password[MAX_NAME_LENGTH];
    printf("Enter customername: ");
    scanf("%s", customer_name);
    printf("Enter password: ");
    scanf("%s", customer_password);
    
    for (int i = 0; i < num_customers; i++) 
    {
        if (strcmp(customers[i].name, customer_name) == 0 && strcmp(customers[i].password, customer_password) == 0) 
        {
            current_customer = &customers[i];
            current_customer->logged_in = 1;
            printf("Login successful!\n");
            return;
        }
    }
    printf("Invalid username or password.\n");
}

// Customer logout function
void customer_logout()
{
    if(current_customer != NULL) 
    {
        current_customer->logged_in = 0;
        current_customer = NULL;
        printf("Logged out successfully!\n");
    }
    else 
    {
        printf("No user currently logged in.\n");
    }
}

// Search available rooms
void search_rooms() 
{
    FILE *roomsFile = fopen("hotel_rooms.txt", "r");
    if (!roomsFile) {
        printf("ERROR: Unable to access room information.\n");
        return;
    }

    char buffer[200];
    int availableCount = 0;
    
    printf("\n=== AVAILABLE ROOMS ===\n");
    printf("%-8s %-12s %-10s %-12s\n", "Room ID", "Type", "Rate", "Status");
    printf("============================================\n");
    
    while (fgets(buffer, sizeof(buffer), roomsFile)) {
        char roomId[10], type[15], status[10];
        int rate;
        
        sscanf(buffer, "%[^,], %[^,], %dRM, %s", roomId, type, &rate, status);
        
        if (strcmp(status, "yes") == 0) {
            printf("%-8s %-12s %-10d Available\n", roomId, type, rate);
            availableCount++;
        }
    }
    
    if (availableCount == 0) {
        printf("No rooms are currently available.\n");
    } else {
        printf("============================================\n");
        printf("Total available rooms: %d\n", availableCount);
    }
    
    fclose(roomsFile);
}

// Make a reservation
void makeReservation() 
{
    if (current_customer == NULL || current_customer->logged_in == 0) 
    {
        printf("You need to log in first to make a reservation.\n");
        return;
    }

    char roomId[10];
    printf("Enter the room ID you want to reserve: ");
    scanf("%s", roomId);

    FILE *roomsFile = fopen("hotel_rooms.txt", "r+");
    if (!roomsFile)
    {
        perror("Unable to open hotel_rooms.txt");
        return;
    }

    char buffer[200], updatedRooms[2000] = "";
    int found = 0, rate;
    char type[10];

    while (fgets(buffer, sizeof(buffer), roomsFile))
    {
        char fileRoomId[10], fileType[10];
        int fileRate;
        char fileStatus[15];

        sscanf(buffer, "%[^,], %[^,], %dRM, %s", fileRoomId, fileType, &fileRate, fileStatus);
        if (strcmp(roomId, fileRoomId) == 0 && strcmp(fileStatus, "no") == 0) 
        {
            printf("ERROR: The room is already reserved.\n");
            fclose(roomsFile);
            return;
        }
        else if (strcmp(roomId, fileRoomId) == 0 && strcmp(fileStatus, "yes") == 0)
        {
            found = 1;
            rate = fileRate;
            strcpy(type, fileType);
            sprintf(buffer, "%s, %s, %dRM, no\n", roomId, type, rate);
        }
        strcat(updatedRooms, buffer);
    }

    if (!found)
    {
        printf("Room ID not found.\n");
        fclose(roomsFile);
        return;
    }

    freopen("hotel_rooms.txt", "w", roomsFile);
    fputs(updatedRooms, roomsFile);
    fclose(roomsFile);

    FILE *bookingFile = fopen("reservation.txt", "a");
    if (!bookingFile)
    {
        perror("Unable to open reservation.txt");
        return;
    }

    fprintf(bookingFile, "%s, %s, %s, %dRM, Reserved by customer\n", current_customer->name, roomId, type, rate);
    fclose(bookingFile);

    current_customer->reserved_room = atoi(roomId);
    printf("Reservation for room %s completed successfully.\n", roomId);
}

// Cancel a reservation
void cancelReservation() 
{
    if (current_customer == NULL || current_customer->logged_in == 0) 
    {
        printf("You need to log in first to cancel a reservation.\n");
        return;
    }

    char roomId[10];
    printf("Enter the room ID to cancel: ");
    scanf("%9s", roomId);

    // Remove from reservation file
    FILE *reservationFile = fopen("reservation.txt", "r");
    if (!reservationFile) {
        printf("ERROR: No reservations found.\n");
        return;
    }

    FILE *tempFile = fopen("temp_reservation.txt", "w");
    if (!tempFile) {
        printf("ERROR: Unable to process cancellation.\n");
        fclose(reservationFile);
        return;
    }

    char buffer[200];
    int found = 0;
    while (fgets(buffer, sizeof(buffer), reservationFile)) {
        char customer[50], room[10], type[10], checkin[12], checkout[12];
        int rate;
        
        sscanf(buffer, "%[^,], %[^,], %[^,], %dRM, %[^,], %[^\n]", 
               customer, room, type, &rate, checkin, checkout);
        
        if (strcmp(current_customer->name, customer) == 0 && strcmp(roomId, room) == 0) {
            found = 1;
            printf("Cancelling reservation for room %s...\n", roomId);
        } else {
            fputs(buffer, tempFile);
        }
    }
    
    fclose(reservationFile);
    fclose(tempFile);

    if (found) {
        remove("reservation.txt");
        rename("temp_reservation.txt", "reservation.txt");
        
        // Update room status to available
        FILE *roomsFile = fopen("hotel_rooms.txt", "r");
        FILE *tempRoomsFile = fopen("temp_rooms.txt", "w");
        
        if (roomsFile && tempRoomsFile) {
            while (fgets(buffer, sizeof(buffer), roomsFile)) {
                char fileRoomId[10], fileType[10], fileStatus[15];
                int fileRate;
                
                sscanf(buffer, "%[^,], %[^,], %dRM, %s", fileRoomId, fileType, &fileRate, fileStatus);
                
                if (strcmp(roomId, fileRoomId) == 0) {
                    sprintf(buffer, "%s, %s, %dRM, yes\n", fileRoomId, fileType, fileRate);
                }
                
                fputs(buffer, tempRoomsFile);
            }
            
            fclose(roomsFile);
            fclose(tempRoomsFile);
            remove("hotel_rooms.txt");
            rename("temp_rooms.txt", "hotel_rooms.txt");
        }
        
        current_customer->reserved_room = -1;
        printf("✓ Reservation cancelled successfully!\n");
    } else {
        remove("temp_reservation.txt");
        printf("ERROR: No matching reservation found for room %s.\n", roomId);
    }
}

// View reservation history
void viewReservations() 
{
    if (current_customer == NULL || current_customer->logged_in == 0) 
    {
        printf("You need to log in first to view your reservation history.\n");
        return;
    }

    FILE *reservationFile = fopen("reservation.txt", "r");
    if (!reservationFile) {
        printf("You have no reservations.\n");
        return;
    }

    char buffer[200];
    int found = 0;
    
    printf("\n=== YOUR RESERVATIONS ===\n");
    printf("%-8s %-12s %-10s %-12s %-12s\n", "Room", "Type", "Rate", "Check-in", "Check-out");
    printf("========================================================\n");
    
    while (fgets(buffer, sizeof(buffer), reservationFile)) {
        char customer[50], room[10], type[10], checkin[12], checkout[12];
        int rate;
        
        sscanf(buffer, "%[^,], %[^,], %[^,], %dRM, %[^,], %[^\n]", 
               customer, room, type, &rate, checkin, checkout);
        
        if (strcmp(current_customer->name, customer) == 0) {
            printf("%-8s %-12s %-10d %-12s %-12s\n", room, type, rate, checkin, 
                   strlen(checkout) > 1 ? checkout : "Pending");
            found = 1;
        }
    }
    
    if (!found) {
        printf("You have no reservations.\n");
    } else {
        printf("========================================================\n");
    }
    
    fclose(reservationFile);
}

// Customer menu
void customer_menu()
{
    int customer_choice;
    while (1)
    {
        printf("\n========== CUSTOMER MENU ==========\n");
        printf("1. Login/Logout\n");
        printf("2. Search for Available Rooms\n");
        printf("3. Make Reservation\n");
        printf("4. Cancel Reservation\n");
        printf("5. View Reservation History\n");
        printf("6. Exit to Main Menu\n");
        printf("===================================\n");
        if (current_customer != NULL && current_customer->logged_in) {
            printf("Logged in as: %s\n", current_customer->name);
        } else {
            printf("Status: Not logged in\n");
        }
        printf("Enter your choice: ");
        scanf("%d", &customer_choice);
        switch(customer_choice)
        {
            case 1:
                if (current_customer == NULL) 
                {
                    customer_login();
                } 
                else 
                {
                    customer_logout();
                }
                break;
            case 2:
                search_rooms();
                break;
            case 3:
                makeReservation();
                break;
            case 4:
                cancelReservation();
                break;
            case 5:
                viewReservations();
                break;
            case 6:
                return;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
}























//guest part



void guest_view_rooms() {
    FILE *file = fopen("hotel_rooms.txt", "r");
    if (file == NULL) {
        printf("ERROR: Unable to access room information.\n");
        return;
    }

    char buffer[200];
    int totalRooms = 0, availableRooms = 0;
    
    printf("\n=== HOTEL ROOMS OVERVIEW ===\n");
    printf("%-8s %-12s %-10s %-12s\n", "Room ID", "Type", "Rate", "Status");
    printf("=============================================\n");
    
    while (fgets(buffer, sizeof(buffer), file)) {
        char roomId[10], type[15], status[10];
        int rate;
        
        sscanf(buffer, "%[^,], %[^,], %dRM, %s", roomId, type, &rate, status);
        
        const char* statusText = (strcmp(status, "yes") == 0) ? "Available" : "Occupied";
        printf("%-8s %-12s %-10d %-12s\n", roomId, type, rate, statusText);
        
        totalRooms++;
        if (strcmp(status, "yes") == 0) {
            availableRooms++;
        }
    }
    
    printf("=============================================\n");
    printf("SUMMARY: %d available out of %d total rooms\n", availableRooms, totalRooms);
    
    fclose(file);
}

void guest_search_rooms() {
    FILE *file = fopen("hotel_rooms.txt", "r");
    if (file == NULL) {
        printf("ERROR: Unable to access room information.\n");
        return;
    }

    int searchType;
    printf("\n=== SEARCH ROOMS ===\n");
    printf("Search by:\n");
    printf("1. Room Type (e.g., Single, Double)\n");
    printf("2. Price Range\n");
    printf("3. Room ID\n");
    printf("4. Available Rooms Only\n");
    printf("Enter choice (1-4): ");
    scanf("%d", &searchType);
    
    char buffer[200];
    int found = 0;
    
    printf("\n--- SEARCH RESULTS ---\n");
    printf("%-8s %-12s %-10s %-12s\n", "Room ID", "Type", "Rate", "Status");
    printf("=============================================\n");

    if (searchType == 1) {
        char searchQuery[50];
        printf("Enter room type to search for: ");
        scanf("%49s", searchQuery);
        
        // Convert to lowercase for case-insensitive search
        for (int i = 0; searchQuery[i]; i++) {
            searchQuery[i] = tolower(searchQuery[i]);
        }
        
        while (fgets(buffer, sizeof(buffer), file)) {
            char roomId[10], type[15], status[10], typeLower[15];
            int rate;
            
            sscanf(buffer, "%[^,], %[^,], %dRM, %s", roomId, type, &rate, status);
            strcpy(typeLower, type);
            for (int i = 0; typeLower[i]; i++) {
                typeLower[i] = tolower(typeLower[i]);
            }
            
            if (strstr(typeLower, searchQuery) != NULL) {
                const char* statusText = (strcmp(status, "yes") == 0) ? "Available" : "Occupied";
                printf("%-8s %-12s %-10d %-12s\n", roomId, type, rate, statusText);
                found = 1;
            }
        }
    } else if (searchType == 2) {
        int minPrice, maxPrice;
        printf("Enter minimum price: ");
        scanf("%d", &minPrice);
        printf("Enter maximum price: ");
        scanf("%d", &maxPrice);
        
        while (fgets(buffer, sizeof(buffer), file)) {
            char roomId[10], type[15], status[10];
            int rate;
            
            sscanf(buffer, "%[^,], %[^,], %dRM, %s", roomId, type, &rate, status);
            
            if (rate >= minPrice && rate <= maxPrice) {
                const char* statusText = (strcmp(status, "yes") == 0) ? "Available" : "Occupied";
                printf("%-8s %-12s %-10d %-12s\n", roomId, type, rate, statusText);
                found = 1;
            }
        }
    } else if (searchType == 3) {
        char searchRoomId[10];
        printf("Enter room ID to search for: ");
        scanf("%9s", searchRoomId);
        
        while (fgets(buffer, sizeof(buffer), file)) {
            char roomId[10], type[15], status[10];
            int rate;
            
            sscanf(buffer, "%[^,], %[^,], %dRM, %s", roomId, type, &rate, status);
            
            if (strcmp(roomId, searchRoomId) == 0) {
                const char* statusText = (strcmp(status, "yes") == 0) ? "Available" : "Occupied";
                printf("%-8s %-12s %-10d %-12s\n", roomId, type, rate, statusText);
                found = 1;
                break;
            }
        }
    } else if (searchType == 4) {
        while (fgets(buffer, sizeof(buffer), file)) {
            char roomId[10], type[15], status[10];
            int rate;
            
            sscanf(buffer, "%[^,], %[^,], %dRM, %s", roomId, type, &rate, status);
            
            if (strcmp(status, "yes") == 0) {
                printf("%-8s %-12s %-10d Available\n", roomId, type, rate);
                found = 1;
            }
        }
    } else {
        printf("Invalid search option.\n");
        fclose(file);
        return;
    }

    if (!found) {
        printf("No rooms found matching your search criteria.\n");
    }
    printf("=============================================\n");

    fclose(file);
}



void guest_menu() {
    while (1) {
        int menu_choice;
        printf("\n========== GUEST MENU ==========\n");
        printf("1. View All Rooms & Availability\n");
        printf("2. Search Rooms by Criteria\n");
        printf("3. Return to Main Menu\n");
        printf("===============================\n");
        printf("Note: Guests can browse but cannot make reservations\n");
        printf("Enter your choice: ");
        scanf("%d", &menu_choice);

        switch (menu_choice) {
            case 1:
                guest_view_rooms();
                break;
            case 2:
                guest_search_rooms();
                break;
            case 3:
                printf("Returning to main menu...\n");
                return;
            default:
                printf("ERROR: Invalid choice! Please enter 1-3.\n");
                break;
        }
    }
}





int main() {
    int loginChoice = 0;
    while(loginChoice != 1) {
        printf("Welcome to Hotel Management System\n");
        printf("1. Administrator\n");
        printf("2. Hotel Staff\n");
        printf("3. Customer\n");
        printf("4. Guest\n");
        printf("5. Exit\n");

        int roleChoice;
        printf("Choose your role: ");
        scanf("%d", &roleChoice);

        if (roleChoice == 1) {
            loginChoice = 1;

            char admin_login[50] = "user123";
            char admin_password[50] = "pass123";
            int attempts = 3;

            char login_enter[50];
            char password_enter[50];

            while (attempts > 0) {
                printf("Enter login: ");
                scanf("%49s", login_enter);
                printf("Enter password: ");
                scanf("%49s", password_enter);

                if (strcmp(login_enter, admin_login) == 0 && strcmp(password_enter, admin_password) == 0) {
                    int menu_choice;
                    while (1) {
                        printf("--- Administrator menu --- \n1. Register new user \n2. Manage existing user \n3. Manage hotel rooms \n4. Logout\n");
                        printf("Enter your choice: ");
                        scanf("%d", &menu_choice);

                        if (menu_choice == 1) {
                            file_write();
                            printf("Registering new user...\n");
                        }
                        else if (menu_choice == 2) {
                            user_manage_file();
                            printf("Managing existing user...\n");
                        }
                        else if (menu_choice == 3) {
                            manage_hotel_rooms();
                            printf("Managing hotel rooms...\n");
                        }
                        else if (menu_choice == 4) {
                            printf("Logging out...\n");
                            break;
                        }
                        else {
                            printf("Invalid choice!\n");
                        }
                    }
                    return 0;
                } else {
                    attempts--;
                    printf("Login or password incorrect. Attempts remaining: %d\n", attempts);
                }
            }

            printf("Too many failed attempts. Exiting...\n");
        }
        else if (roleChoice == 2) {
            loginChoice = 1;

            char staff_login[50] = "staff123";
            char staff_password[50] = "staffpass";
            int attempts = 3;

            char login_enter[50];
            char password_enter[50];

            while (attempts > 0) {
                printf("Enter staff login: ");
                scanf("%49s", login_enter);
                printf("Enter staff password: ");
                scanf("%49s", password_enter);

                if (strcmp(login_enter, staff_login) == 0 && strcmp(password_enter, staff_password) == 0) {
                    hotelStaff();
                    break;
                } else {
                    attempts--;
                    printf("Login or password incorrect. Attempts remaining: %d\n", attempts);
                }
            }

            if (attempts == 0) {
                printf("Too many failed attempts. Exiting...\n");
            }
        }
        else if (roleChoice == 3) {
            loginChoice = 1;
            customer_menu();
        }
        else if (roleChoice == 4) {
            loginChoice = 1;
            guest_menu();
        }
        else if (roleChoice == 5) {
            loginChoice = 1;
            printf("Exiting...\n");
            break;
        }
        else {
            printf("Invalid choice\n");
        }
    }

    return 1;
}