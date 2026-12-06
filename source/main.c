#include <nds.h>
#include <stdio.h>

PrintConsole topConsole;
PrintConsole bottomConsole;

int main(void) {
    // Инициализация верхнего экрана (0)
    consoleInit(&topConsole, 0, BgType_Text4bpp, BgSize_T_256x256, 0, 2, true, true);
    // Инициализация нижнего экрана (1)
    consoleInit(&bottomConsole, 0, BgType_Text4bpp, BgSize_T_256x256, 1, 2, false, true);

    touchPosition touch;
    int score = 0;
    int currentPassenger = 0;
    int maxPassengers = 5;
    int gameState = 0; // 0 - Обслуживание, 1 - Взлет

    while (1) {
        scanKeys();
        touchRead(&touch);

        // --- ВЕРХНИЙ ЭКРАН (Салон) ---
        consoleSelect(&topConsole);
        consoleClear();
        
        printf("=== SALON ===\n");
        printf("Passenger %d / %d\n", currentPassenger + 1, maxPassengers);
        printf("Score: $%d\n", score);

        if (currentPassenger < maxPassengers) {
            printf("\nPassenger is waiting...\n");
            printf("Check bottom screen!\n");
        } else {
            printf("\nAll passengers served!\n");
            printf("Ready for takeoff!\n");
        }

        // --- НИЖНИЙ ЭКРАН (Панель управления) ---
        consoleSelect(&bottomConsole);
        consoleClear();

        if (gameState == 0) {
            if (currentPassenger < maxPassengers) {
                printf("=== CONTROL PANEL ===\n");
                printf("Tap to serve passenger\n\n");
                printf("1. [ BAG ]\n");
                printf("2. [ FOOD ]\n");
                printf("3. [ DRINK ]\n");
                printf("4. [ BELT ]\n");
                printf("5. [ NEXT ]\n");

                if (keysDown() & KEY_TOUCH) {
                    // Если нажали в зону кнопок
                    if (touch.px > 20 && touch.px < 200 && touch.py > 40 && touch.py < 180) {
                        score += 50;
                        currentPassenger++;
                    }
                }
            } else {
                printf("=== FLIGHT READY ===\n");
                printf("Press A to takeoff\n");
                
                if (keysDown() & KEY_A) {
                    gameState = 1;
                }
            }
        } else {
            printf("=== AUTOPILOT ===\n");
            printf("Flying to Dubai...\n");
            printf("Press B to return\n");
            if (keysDown() & KEY_B) {
                gameState = 0;
                score = 0;
                currentPassenger = 0;
            }
        }

        // --- ВЗЛЕТ (Если нажали A) ---
        if (gameState == 1) {
            consoleSelect(&topConsole);
            consoleClear();
            printf("\n\n\n   TAKING OFF...\n\n\n");
        }

        swiWaitForVBlank();
    }
    return 0;
}
