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

//define matrix
char matrixPad[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

DigitalOut matrixRow[4] = {row1, row2, row3, row4};
DigitalIn matrixCol[4] = {col1, col2, col3, col4};

//Function to determine what position of the matrix keypad has been pressed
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


int main() {
    //initialise columns on matrix pad as pull up
    col1.mode(PullDown);
    col2.mode(PullDown);
    col3.mode(PullDown);
    col4.mode(PullDown);

    while (true) {
        char pressed = matrixPressed();
        if (pressed != 0) {
            printf("%c\n", pressed);
        }
        ThisThread::sleep_for(200ms);
    }
}
