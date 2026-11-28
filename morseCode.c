/*
Morse Code Translator by Richard Tremblay
Version: 1.0

Email: rjtremblayswork@gmail.com
Github: https://github.com/Barge99
LinkedIn: https://www.linkedin.com/in/richard-tremblay-a9b325359/
*/

#include <stdio.h>
#include "pico/stdlib.h"

char message[200] = {0};
char c = '\0';
int indexing = 0;
int indexing2 = 0;
int check = 0;

char* table[] = {//Fixed size lookup table for morse code patterns used rather than more sophisticated techniques to stay within hardware constraints//
    ".-",//A
    "-...",//B
    "-.-.",//C
    "-..",//D
    ".",//E
    "..-.",//F
    "--.",//G
    "....",//H
    "..",//I
    ".---",//J
    "-.-",//K
    ".-..",//L
    "--",//M
    "-.",//N
    "---",//O
    ".--.",//P
    "--.-",//Q
    ".-.",//R
    "...",//S
    "-",//T
    "..-",//U
    "...-",//V
    ".--",//W
    "-..-",//X
    "-.--",//Y
    "--.."//Z
                };

// dot/dash/space functions created to improve modularity and code readablility.
//Uses led on/off integer values along with sleep durations to determine length of time led is on or off//
void dot() {
    gpio_put(PICO_DEFAULT_LED_PIN, 1);
    sleep_ms(100);
    gpio_put(PICO_DEFAULT_LED_PIN, 0);
    sleep_ms(700);
}

void dash() {
    gpio_put(PICO_DEFAULT_LED_PIN, 1);
    sleep_ms(600);
    gpio_put(PICO_DEFAULT_LED_PIN, 0);
    sleep_ms(700);
}

void space() {
    sleep_ms(2000);
}

//input function used to take text input from user one character at a time and store it in the message array. Checks input for enter key to end input and exit function.
void input() {

    int incoming;
    if(check == 0) {
        puts("Please enter your message to be transmitted\n-Click Enter when finished-");
    } else {
        puts("\n======\n");
        puts("Please enter your message to be transmitted\n-Click Enter when finished-");
    }
    

    while(incoming != '\r') {

    incoming = getchar_timeout_us(0); //Uses 0ms cycles using getchar_timeout_us() function to check for input if none(-1) is recieved loop repeats and 0ms cycle restarts.//
    
    c = (char)getchar();

    if(incoming == -1) {

        return;

    } else {
        
        if(c == '\r') {
            puts("\n");
            return;
            
        } else {
            if(c > 96 && c < 123 ) { //Uses ascii math to determine if a entered character is lowercase and converts it to uppercase for translation.//
                c = c - 32; 
                printf("%c",c);
                fflush(stdout); //Uses fflush(stout) to clear the buffer after each character input as to not combine multiple characters into one input and corrupt data.//
            } else {
                printf("%c",c);
                fflush(stdout);
            }
        }
    }

    if(indexing < 199) { // Restricts user from entering message longer than buffer allows
        message[indexing] = c;
        indexing++;
    } else {
        puts("You have hit the 200 character limit\nTransmitting message...\n");
        return;
    }
    
    }
                        }

void translate() { 
    indexing = 0;

    while(message[indexing] != '\0') { //Uses nested while loops to iterate through each element of the message array while using the morse code lookup table to translate into dots, dashes, or spaces using the appropriate function.//
        if(( message[indexing] >= 'A' && message[indexing] <= 'Z') || (message[indexing] >= '0' && message[indexing] <= '9') || (message[indexing] >= 'a' && message[indexing] <= 'z')) { // Check to make sure only aplpha numeric characters are translated
            indexing++;
            continue;
        }
        if(message[indexing] == ' ') {
                space();
                indexing++;
                puts("space");
                puts("\n======\n");
            }
        indexing2 = 0;

        while(table[(int)message[indexing] - 65][indexing2] != '\0'){ //Uses 2D arrays to associate a letter with a string of '.' or '-' and then iterates through the string using the dot and dash functions to transmit through the led on the pico board.//

            if(table[(int)message[indexing] - 65][indexing2] == '.') {   
                dot();
                indexing2++;
                puts(".");
            } else if(table[(int)message[indexing] - 65][indexing2] == '-') {
                dash();
                indexing2++;
                puts("-");
            }
        }
        if(message[indexing + 1] != '\0') {
            puts("\n======\n");
        }
        indexing++;
    }
}

int main() {

    stdio_init_all();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

while(true) {
    
    if(check == 0) {
        sleep_ms(10000); //Sleep for 10 seconds to avoid race condition where the program runs faster than a serial monitor can initialize.//
    }

    input();
    check++;

    translate();
}
}