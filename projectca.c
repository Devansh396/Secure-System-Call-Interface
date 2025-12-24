#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

// --- Security Credentials ---
#define REQUIRED_USER "devansh"
#define REQUIRED_PASS "devansh123"

typedef struct {
    char username[20];
    bool isAuthenticated;
} Session;

// --- Security Logging Mechanism ---
void log_event(const char *user, const char *action, const char *status) {
    FILE *file = fopen("security_audit.log", "a");
    if (!file) return;

    time_t now = time(NULL);
    char *ts = ctime(&now);
    ts[strlen(ts) - 1] = '\0'; // Remove newline for clean logging

    fprintf(file, "[%s] USER: %-10s | ACTION: %-15s | STATUS: %s\n", ts, user, action, status);
    fclose(file);
}

// --- Secure System Call Interface ---
void execute_secure_call(Session *s, int choice) {
    if (!s->isAuthenticated) {
        printf("\n[!] FATAL ERROR: Session corrupted. Access Denied.\n");
        return;
    }

    switch(choice) {
        case 1:
            printf("\n>>> Accessing System Hardware Logs...\n");
            printf("[Result]: All systems operational.\n");
            log_event(s->username, "VIEW_LOGS", "SUCCESS");
            break;
        case 2:
            printf("\n>>> Encrypting User Directory...\n");
            printf("[Result]: Encryption Complete (AES-256).\n");
            log_event(s->username, "ENCRYPT_DIR", "SUCCESS");
            break;
        case 3:
            printf("\n>>> Initializing Secure Firewall Update...\n");
            printf("[Result]: Update Applied.\n");
            log_event(s->username, "FIREWALL_UPDT", "SUCCESS");
            break;
        default:
            printf("\nInvalid selection.\n");
    }
}

// --- User Interface ---
int main() {
    Session current_session = {"", false};
    char input_user[20];
    char input_pass[20];
    int choice;

    printf("==================================================\n");
    printf("     SECURE SYSTEM CALL TERMINAL - LOGIN          \n");
    printf("==================================================\n");

    // 1. Authentication Step
    printf("Enter Username: ");
    scanf("%19s", input_user);
    printf("Enter Password: ");
    scanf("%19s", input_pass);

    // Validate Credentials
    if (strcmp(input_user, REQUIRED_USER) == 0 && strcmp(input_pass, REQUIRED_PASS) == 0) {
        current_session.isAuthenticated = true;
        strcpy(current_session.username, input_user);
        
        // 2. User-Friendly Login Success Screen
        system("cls"); // Clears the screen for a clean UI
        printf("\n**************************************************\n");
        printf("  WELCOME, %s! \n", current_session.username);
        printf("  Access Level: ADMINISTRATIVE\n");
        printf("  Session Started: %s", ctime(&(time_t){time(NULL)}));
        printf("**************************************************\n");
        log_event(current_session.username, "LOGIN", "SUCCESS");
    } else {
        printf("\n[X] ERROR: Unauthorized Access. Credentials rejected.\n");
        log_event(input_user, "LOGIN_ATTEMPT", "FAILED_INVALID_CREDS");
        system("PAUSE");
        return 1;
    }

    // 3. Post-Login Command Menu
    while(1) {
        printf("\n--- SECURE COMMAND MENU ---\n");
        printf("1. View System Hardware Status\n");
        printf("2. Encrypt Data Directories\n");
        printf("3. Update Security Firewall\n");
        printf("4. Logout and Exit\n");
        printf("Selection > ");
        scanf("%d", &choice);

        if (choice == 4) {
            log_event(current_session.username, "LOGOUT", "SUCCESS");
            break;
        }
        
        execute_secure_call(&current_session, choice);
    }

    printf("\nSession Terminated. Secure logs updated.\n");
    system("PAUSE");
    return 0;
}
