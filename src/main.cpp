#include "mbed.h"

//communication with board
UnbufferedSerial uartUsb(USBTX, USBRX, 115200);

//Initialise pins
DigitalIn col1(PB_12);
DigitalIn col2(PB_13);
DigitalIn col3(PB_15);
DigitalIn col4(PC_6);
DigitalOut row1(PB_3);
DigitalOut row2(PB_5);
DigitalOut row3(PC_7);
DigitalOut row4(PA_15);

//constants used
constexpr int NUM_OF_KEYS = 4;
constexpr int DEBOUNCE_TIME = 30;

//define matrix
char matrixPad[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

DigitalOut matrixRow[4] = {row1, row2, row3, row4};
DigitalIn matrixCol[4] = {col1, col2, col3, col4};

typedef enum {
    MATRIX_DETECTED,
    MATRIX_DEBOUNCE,
    MATRIX_KEY_PRESSED
} matrixState_t;

//initialise stuff used in code
void init() {
    col1.mode(PullDown);
    col2.mode(PullDown);
    col3.mode(PullDown);
    col4.mode(PullDown);
    matrixState_t matrixState = MATRIX_DETECTED;
}

//Function to check for a key press on matrix pad
char matrixPressed() {
    for (auto row: matrixRow) {
        row = false;
    }
    for (int row = 0; row < NUM_OF_KEYS; row++) {
        matrixRow[row] = 1;
        ThisThread::sleep_for(200ms);

        for (int col = 0; col < NUM_OF_KEYS; col++) {
            if (matrixCol[col]) {
                return matrixPad[row][col];
            }
        }
        matrixRow[row] = 1;
    }
    return 0;
}

//Function to debounce a keypress
char matrixDebounce() {
    char oldKey = matrixPressed();
    char newKey = '\0';
    if (oldKey != '\0') {
        ThisThread::sleep_for(DEBOUNCE_TIME);
        newKey = matrixPressed();
        if (newKey == oldKey) {
            return newKey;
        }
    }
    //switch back to scanning
    return 0;
}


int main() {
    init();
    while (true) {
        char pressed = matrixDebounce();
        if (pressed != 0) {
            printf("\nenter character:\n");
            printf("%c", pressed);
            ThisThread::sleep_for(200ms);
        }
    }
}
//Function to control the operation of the matrix keypad
// char readMatrix() {
//     char keyPressed = '\0';
//     char keyHeld = '\0';
//     char keyReleased = '\0';
//     int debounceTimer = 0;
//
//     while (true) {
//         switch (matrixState) {
//             case MATRIX_DETECTED:
//                 keyPressed = matrixPressed();
//                 if (keyPressed != 0) {
//                     debounceTimer = 0;
//                     keyHeld = keyPressed;
//                     matrixState = MATRIX_DEBOUNCE;
//                 }
//                 break;
//
//             case MATRIX_DEBOUNCE:
//                 if (debounceTimer >= DEBOUNCE_TIME) {
//                     keyPressed = matrixPressed();
//                     if (keyPressed == keyHeld) {
//                         matrixState = MATRIX_KEY_PRESSED;
//                     } else {
//                         matrixState = MATRIX_DETECTED;
//                     }
//                 }
//                 debounceTimer = debounceTimer + 10; //milliseconds
//                 break;
//
//             case MATRIX_KEY_PRESSED:
//                 keyPressed = matrixPressed();
//                 if (keyPressed != keyHeld) {
//                     if (keyPressed == '\0') {
//                         keyReleased = keyHeld;
//                     }
//                     matrixState = MATRIX_DETECTED;
//                 }
//                 break;
//         }
//         return keyReleased;
//     }
// }